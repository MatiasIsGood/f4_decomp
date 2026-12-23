// src/f4staging/f4blk_141bd0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141bd8150
namespace f4m_141bd8150 {
extern "C" void FUN_141b965e0(void* self);
extern "C" void* DAT_142e1b298;

struct NiVectorExtraData_141bd8150 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
};

extern "C" NiVectorExtraData_141bd8150* FUN_141bd8150(NiVectorExtraData_141bd8150* self, const uint32_t* src)
{
    FUN_141b965e0(self);
    self->vtable = &DAT_142e1b298;
    self->unk18 = src[0];
    self->unk1c = src[1];
    self->unk20 = src[2];
    self->unk24 = src[3];
    return self;
}
}   // namespace f4m_141bd8150

// @f4 0x141bd81a0
namespace f4m_141bd81a0 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	float f18;
	float f1c;
	float f20;
	unsigned int u24;
};

struct Arg1
{
	float f0;
	float f4;
	float f8;
};

extern void* DAT_142e1b298[];
void FUN_141b965e0();

Object* FUN_141bd81a0(Object* apThis, Arg1* apArg1)
{
	FUN_141b965e0();
	apThis->pVtable = DAT_142e1b298;
	float v0 = apArg1->f0;
	float v1 = apArg1->f4;
	float v2 = apArg1->f8;
	apThis->u24 = 0;
	apThis->f18 = v0;
	apThis->f1c = v1;
	apThis->f20 = v2;
	return apThis;
}
}   // namespace f4m_141bd81a0

// @f4 0x141bd8240
namespace f4m_141bd8240 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
	unsigned __int64 u20;
};
extern void* DAT_142e1b298[];
void FUN_141b965e0(Object* apThis);

Object* FUN_141bd8240(Object* apThis)
{
	FUN_141b965e0(apThis);
	apThis->pVtable = DAT_142e1b298;
	apThis->u20 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_141bd8240

// @f4 0x141bd82a0
namespace f4m_141bd82a0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_141b96670(void* object);

// src: RTTI (NiVectorExtraData, vtable slot 0 is its scalar deleting destructor)
class NiVectorExtraData
{
public:
	virtual ~NiVectorExtraData() { FUN_141b96670(this); }

	void* FUN_141bd82a0(unsigned int flags);
};

void* NiVectorExtraData::FUN_141bd82a0(unsigned int flags)
{
	this->NiVectorExtraData::~NiVectorExtraData();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141bd82a0

// @f4 0x141bd8300
namespace f4m_141bd8300 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a5c0;

class NiVectorExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiVectorExtraData::GetRTTI() const
{
    return &DAT_145c0a5c0;
}
}   // namespace f4m_141bd8300

// @f4 0x141bd8310
namespace f4m_141bd8310 {
extern "C" void* DAT_145c0a618;
extern "C" void* DAT_145c0a610;
extern "C" void* DAT_145c0a608;
extern "C" uint32_t DAT_145c0a5f0;
extern "C" void* DAT_145c0a5e8;
extern "C" void* DAT_145c0a5e0;
extern "C" void* FUN_141b3d6c0(uint32_t size);
extern "C" void FUN_141b1b9b0(void* a, void* b);
extern "C" void* FUN_141b1bb40(void* a, void* b);

extern "C" void* FUN_141bd8310()
{
    void* rax = DAT_145c0a618;
    if (rax != nullptr) {
        DAT_145c0a618 = *static_cast<void**>(rax);
        return rax;
    }
    uint8_t* p = static_cast<uint8_t*>(DAT_145c0a610);
    uint8_t* next = p + 0x18;
    if (next <= static_cast<uint8_t*>(DAT_145c0a608)) {
        DAT_145c0a610 = next;
        return p;
    }
    void* rbx;
    void* rdi = nullptr;
    if (DAT_145c0a5f0 != 0) {
        rbx = DAT_145c0a5e8;
        if (rbx == nullptr || *reinterpret_cast<uint16_t*>(static_cast<uint8_t*>(rbx) + 0x1a) == 0) {
            rbx = DAT_145c0a5e0;
        }
    } else {
        void* mem = FUN_141b3d6c0(0x2000);
        rbx = static_cast<uint8_t*>(mem) + 0x1fe0;
        FUN_141b1b9b0(&DAT_145c0a5e0, rbx);
    }
    if (rbx != nullptr) {
        rdi = FUN_141b1bb40(&DAT_145c0a5e0, rbx);
    }
    return rdi;
}
}   // namespace f4m_141bd8310

// @f4 0x141bd8410
namespace f4m_141bd8410 {
// The array of pending entries is stored in a lazily maintained global pointer;
// draining it repeatedly consumes entries until the pointer becomes null.
extern "C" void* DAT_145c0a5e0;
extern "C" void* DAT_145c0a600;

extern "C" void FUN_141b1b950(void** entries, void* entry);

void NiFree(void* p);

void FUN_141bd8410() {
    while (DAT_145c0a5e0)
        FUN_141b1b950(&DAT_145c0a5e0, DAT_145c0a5e0);
    if (DAT_145c0a600)
        NiFree(DAT_145c0a600);
}
}   // namespace f4m_141bd8410

// @f4 0x141bd8460
namespace f4m_141bd8460 {
extern "C" void FUN_141b1b920(void* self);
extern "C" void* FUN_141b3d6c0(uint64_t size);

struct Cls_141bd8460 {
    uint8_t unk00[0x1c];
    uint32_t f1c;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
};

extern "C" Cls_141bd8460* FUN_141bd8460(Cls_141bd8460* self, uint64_t size)
{
    FUN_141b1b920(self);
    self->f1c = 0x18;
    self->f20 = nullptr;
    self->f28 = nullptr;
    self->f30 = nullptr;
    self->f38 = nullptr;
    if (size > 0x18) {
        void* p = FUN_141b3d6c0(size);
        self->f20 = p;
        self->f30 = p;
        self->f28 = static_cast<uint8_t*>(p) + size;
    }
    return self;
}
}   // namespace f4m_141bd8460

// @f4 0x141bd84c0
namespace f4m_141bd84c0 {
extern "C" void FUN_141b1b920(void* self);
extern "C" void* FUN_141b3d6c0(uint64_t size);

struct Cls_141bd8460 {
    uint8_t unk00[0x1c];
    uint32_t f1c;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
};

extern "C" Cls_141bd8460* FUN_141bd84c0(Cls_141bd8460* self, uint64_t size)
{
    FUN_141b1b920(self);
    self->f1c = 0x18;
    self->f20 = nullptr;
    self->f28 = nullptr;
    self->f30 = nullptr;
    self->f38 = nullptr;
    if (size > 0x18) {
        void* p = FUN_141b3d6c0(size);
        self->f20 = p;
        self->f30 = p;
        self->f28 = static_cast<uint8_t*>(p) + size;
    }
    return self;
}
}   // namespace f4m_141bd84c0

// @f4 0x141bd8520
namespace f4m_141bd8520 {
extern "C" void FUN_141b1b950(void* self, void* node);
extern "C" void FUN_141b3d920(void* ptr);
extern "C" void FUN_141b1b940(void* self);

struct List_141bd8520 {
    void* head;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" void FUN_141bd8520(List_141bd8520* self)
{
    void* node = self->head;
    if (node != nullptr) {
        do {
            FUN_141b1b950(self, node);
            node = self->head;
        } while (node != nullptr);
    }
    if (self->unk20 != nullptr) {
        FUN_141b3d920(self->unk20);
    }
    FUN_141b1b940(self);
}
}   // namespace f4m_141bd8520

// @f4 0x141bd8560
namespace f4m_141bd8560 {
extern "C" void FUN_141b1b950(void* self, void* node);
extern "C" void FUN_141b3d920(void* ptr);
extern "C" void FUN_141b1b940(void* self);

struct List_141bd8520 {
    void* head;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" void FUN_141bd8560(List_141bd8520* self)
{
    void* node = self->head;
    if (node != nullptr) {
        do {
            FUN_141b1b950(self, node);
            node = self->head;
        } while (node != nullptr);
    }
    if (self->unk20 != nullptr) {
        FUN_141b3d920(self->unk20);
    }
    FUN_141b1b940(self);
}
}   // namespace f4m_141bd8560

// @f4 0x141bd8640
namespace f4m_141bd8640 {
extern "C" void FUN_141b1b950(void* self, void* node);
extern "C" void FUN_141b3d920(void* ptr);

struct List_141bd8640 {
    void* head;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" void FUN_141bd8640(List_141bd8640* self)
{
    void* node = self->head;
    if (node != nullptr) {
        do {
            FUN_141b1b950(self, node);
            node = self->head;
        } while (node != nullptr);
    }
    void* p = self->unk20;
    if (p != nullptr) {
        FUN_141b3d920(p);
    }
}
}   // namespace f4m_141bd8640

// @f4 0x141bd86b0
namespace f4m_141bd86b0 {
struct Entry
{
    uint8_t unknown000[0x1a];
    uint16_t unknown01a;
};

struct Object
{
    Entry* unknown000;
    Entry* unknown008;
    uint32_t unknown010;
};

struct Buffer
{
    uint8_t unknown000[0x1fe0];
    Entry unknown1fe0;
};

Buffer* FUN_141b3d6c0(uint32_t size);
void* FUN_141b1b9b0(void* object, void* buffer);
int FUN_141b1bb40(void* object, void* target);

int FUN_141bd86b0(Object* object, Object* source)
{
    Entry* target;
    if (source->unknown010 != 0)
    {
        target = source->unknown008;
        if (target == nullptr || target->unknown01a == 0)
            target = source->unknown000;
    }
    else
    {
        Buffer* buffer = FUN_141b3d6c0(0x2000);
        target = &buffer->unknown1fe0;
        FUN_141b1b9b0(source, target);
    }
    if (target)
        return FUN_141b1bb40(source, target);
    return 0;
}
}   // namespace f4m_141bd86b0

// @f4 0x141bd8720
namespace f4m_141bd8720 {
namespace BSSmallBlockAllocatorUtil
{
struct BlockPage;

struct Pool
{
    BlockPage* pPageList;
    BlockPage* pCurrAlloc;
    unsigned int TotalFreeBlocks;
    unsigned int TotalAllocatedBlocks;
    unsigned int TotalBytes;
    unsigned int ElementSize;
};
}

namespace BSSmallBlockAllocatorUtil
{
struct BlockPage
{
    BlockPage* pNext;
    BlockPage* pPrev;
};
}

extern "C" char* FUN_141b1b910(BSSmallBlockAllocatorUtil::BlockPage* apPage);
extern "C" bool FUN_141b1bc20(BSSmallBlockAllocatorUtil::Pool* apPool, BSSmallBlockAllocatorUtil::BlockPage* apPage, void* apPtr);
extern "C" void FUN_141b1b950(BSSmallBlockAllocatorUtil::Pool* apPool, BSSmallBlockAllocatorUtil::BlockPage* apPage);
extern "C" void FUN_141b3d920(void* apPtr);

namespace BSSmallBlockAllocatorUtil
{
namespace
{
struct BSPointerAllocatorPageAllocatorSingleThread
{
};
}

template <class T>
struct ExternalAllocHelper
{
    bool ExternalDealloc(void* apPtr, Pool& arPool);
};

// src: PC_PDB_2019 0x141bd8720
bool ExternalAllocHelper<BSPointerAllocatorPageAllocatorSingleThread>::ExternalDealloc(void* apPtr, Pool& arPool)
{
    BlockPage* pFirst = arPool.pPageList;
    bool result = false;
    if (pFirst != 0)
    {
        BlockPage* pPage = pFirst;
        do
        {
            char* pStart = FUN_141b1b910(pPage);
            if ((uint8_t*)apPtr >= (uint8_t*)pStart && (uint8_t*)apPtr < (uint8_t*)pStart + 0x2000)
            {
                if (FUN_141b1bc20(&arPool, pPage, apPtr))
                {
                    FUN_141b1b950(&arPool, pPage);
                    FUN_141b3d920(FUN_141b1b910(pPage));
                }
                result = true;
                break;
            }
            pPage = pPage->pPrev;
        } while (pPage != pFirst);
    }
    return result;
}
}
}   // namespace f4m_141bd8720

// @f4 0x141bd88f0
namespace f4m_141bd88f0 {
extern "C" void FUN_141bc9d70(void* self, void* other);

struct Obj_141bd88f0 {
    uint8_t unk000[0x150];
    uint32_t unk150;
    uint32_t unk154;
    uint32_t unk158;
};

extern "C" void FUN_141bd88f0(Obj_141bd88f0* self, Obj_141bd88f0* other)
{
    FUN_141bc9d70(self, other);
    other->unk150 = self->unk150;
    other->unk154 = self->unk154;
    other->unk158 = self->unk158;
}
}   // namespace f4m_141bd88f0

// @f4 0x141bd8940
namespace f4m_141bd8940 {
struct Binary_141bd8940 {
    virtual void Slot00(); virtual void Slot08(); virtual void Slot10(); virtual void Slot18(); virtual void Slot20();
    virtual unsigned __int64 Transfer(void*, unsigned int);
    unsigned __int64 position;
};
struct Stream_141bd8940 {
    unsigned __int64 unk000;
    unsigned __int64 unk008;
    unsigned __int64 unk010;
    unsigned __int64 unk018;
    unsigned __int64 unk020;
    unsigned __int64 unk028;
    unsigned __int64 unk030;
    unsigned __int64 unk038;
    unsigned __int64 unk040;
    unsigned __int64 unk048;
    unsigned __int64 unk050;
    unsigned __int64 unk058;
    unsigned __int64 unk060;
    unsigned __int64 unk068;
    unsigned __int64 unk070;
    unsigned __int64 unk078;
    unsigned __int64 unk080;
    unsigned __int64 unk088;
    unsigned __int64 unk090;
    unsigned __int64 unk098;
    unsigned __int64 unk0a0;
    unsigned __int64 unk0a8;
    unsigned __int64 unk0b0;
    unsigned __int64 unk0b8;
    unsigned __int64 unk0c0;
    unsigned __int64 unk0c8;
    unsigned __int64 unk0d0;
    unsigned __int64 unk0d8;
    unsigned __int64 unk0e0;
    unsigned __int64 unk0e8;
    unsigned __int64 unk0f0;
    unsigned __int64 unk0f8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    unsigned __int64 unk160;
    unsigned __int64 unk168;
    unsigned __int64 unk170;
    unsigned __int64 unk178;
    unsigned __int64 unk180;
    unsigned __int64 unk188;
    unsigned __int64 unk190;
    unsigned __int64 unk198;
    unsigned __int64 unk1a0;
    unsigned __int64 unk1a8;
    unsigned __int64 unk1b0;
    unsigned __int64 unk1b8;
    unsigned __int64 unk1c0;
    unsigned __int64 unk1c8;
    unsigned __int64 unk1d0;
    unsigned __int64 unk1d8;
    unsigned __int64 unk1e0;
    unsigned __int64 unk1e8;
    unsigned __int64 unk1f0;
    unsigned __int64 unk1f8;
    unsigned __int64 unk200;
    unsigned __int64 unk208;
    unsigned __int64 unk210;
    unsigned __int64 unk218;
    unsigned __int64 unk220;
    unsigned __int64 unk228;
    unsigned __int64 unk230;
    unsigned __int64 unk238;
    unsigned __int64 unk240;
    unsigned __int64 unk248;
    unsigned __int64 unk250;
    unsigned __int64 unk258;
    unsigned __int64 unk260;
    unsigned __int64 unk268;
    unsigned __int64 unk270;
    unsigned __int64 unk278;
    unsigned __int64 unk280;
    unsigned __int64 unk288;
    unsigned __int64 unk290;
    unsigned __int64 unk298;
    unsigned __int64 unk2a0;
    unsigned __int64 unk2a8;
    unsigned __int64 unk2b0;
    unsigned __int64 unk2b8;
    unsigned __int64 unk2c0;
    unsigned __int64 unk2c8;
    unsigned __int64 unk2d0;
    unsigned __int64 unk2d8;
    unsigned __int64 unk2e0;
    unsigned __int64 unk2e8;
    unsigned __int64 unk2f0;
    unsigned __int64 unk2f8;
    unsigned __int64 unk300;
    unsigned __int64 unk308;
    unsigned __int64 unk310;
    unsigned __int64 unk318;
    unsigned __int64 unk320;
    unsigned __int64 unk328;
    unsigned __int64 unk330;
    unsigned __int64 unk338;
    unsigned __int64 unk340;
    unsigned __int64 unk348;
    unsigned __int64 unk350;
    unsigned __int64 unk358;
    unsigned __int64 unk360;
    unsigned __int64 unk368;
    unsigned __int64 unk370;
    unsigned __int64 unk378;
    unsigned __int64 unk380;
    unsigned __int64 unk388;
    unsigned __int64 unk390;
    Binary_141bd8940* binary;
};
struct BSLODTriShape {
    unsigned __int64 unk000;
    unsigned __int64 unk008;
    unsigned __int64 unk010;
    unsigned __int64 unk018;
    unsigned __int64 unk020;
    unsigned __int64 unk028;
    unsigned __int64 unk030;
    unsigned __int64 unk038;
    unsigned __int64 unk040;
    unsigned __int64 unk048;
    unsigned __int64 unk050;
    unsigned __int64 unk058;
    unsigned __int64 unk060;
    unsigned __int64 unk068;
    unsigned __int64 unk070;
    unsigned __int64 unk078;
    unsigned __int64 unk080;
    unsigned __int64 unk088;
    unsigned __int64 unk090;
    unsigned __int64 unk098;
    unsigned __int64 unk0a0;
    unsigned __int64 unk0a8;
    unsigned __int64 unk0b0;
    unsigned __int64 unk0b8;
    unsigned __int64 unk0c0;
    unsigned __int64 unk0c8;
    unsigned __int64 unk0d0;
    unsigned __int64 unk0d8;
    unsigned __int64 unk0e0;
    unsigned __int64 unk0e8;
    unsigned __int64 unk0f0;
    unsigned __int64 unk0f8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned int value150, value154, value158;
    void FUN_141bc9d80(Stream_141bd8940*);
    void FUN_141bd8940(Stream_141bd8940*);
};
void BSLODTriShape::FUN_141bd8940(Stream_141bd8940* stream) {
    FUN_141bc9d80(stream);
    Binary_141bd8940* binary=stream->binary;
    binary->position += binary->Transfer(&value150, 12);
}
}   // namespace f4m_141bd8940

// @f4 0x141bd8990
namespace f4m_141bd8990 {
void FUN_141bc9d90();

void FUN_141bd8990(void)
{
    FUN_141bc9d90();
    return;
}
}   // namespace f4m_141bd8990

// @f4 0x141bd89a0
namespace f4m_141bd89a0 {
void FUN_141bc9da0();

void FUN_141bd89a0(void)
{
    FUN_141bc9da0();
    return;
}
}   // namespace f4m_141bd89a0

// @f4 0x141bd89b0
namespace f4m_141bd89b0 {
struct Binary_141bd89b0 {
    virtual void Slot00(); virtual void Slot08(); virtual void Slot10(); virtual void Slot18(); virtual void Slot20();
    virtual void Slot28();
    virtual unsigned __int64 Transfer(void*, unsigned int);
    unsigned __int64 position;
};
struct Stream_141bd89b0 {
    unsigned __int64 unk000;
    unsigned __int64 unk008;
    unsigned __int64 unk010;
    unsigned __int64 unk018;
    unsigned __int64 unk020;
    unsigned __int64 unk028;
    unsigned __int64 unk030;
    unsigned __int64 unk038;
    unsigned __int64 unk040;
    unsigned __int64 unk048;
    unsigned __int64 unk050;
    unsigned __int64 unk058;
    unsigned __int64 unk060;
    unsigned __int64 unk068;
    unsigned __int64 unk070;
    unsigned __int64 unk078;
    unsigned __int64 unk080;
    unsigned __int64 unk088;
    unsigned __int64 unk090;
    unsigned __int64 unk098;
    unsigned __int64 unk0a0;
    unsigned __int64 unk0a8;
    unsigned __int64 unk0b0;
    unsigned __int64 unk0b8;
    unsigned __int64 unk0c0;
    unsigned __int64 unk0c8;
    unsigned __int64 unk0d0;
    unsigned __int64 unk0d8;
    unsigned __int64 unk0e0;
    unsigned __int64 unk0e8;
    unsigned __int64 unk0f0;
    unsigned __int64 unk0f8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    unsigned __int64 unk160;
    unsigned __int64 unk168;
    unsigned __int64 unk170;
    unsigned __int64 unk178;
    unsigned __int64 unk180;
    unsigned __int64 unk188;
    unsigned __int64 unk190;
    unsigned __int64 unk198;
    unsigned __int64 unk1a0;
    unsigned __int64 unk1a8;
    unsigned __int64 unk1b0;
    unsigned __int64 unk1b8;
    unsigned __int64 unk1c0;
    unsigned __int64 unk1c8;
    unsigned __int64 unk1d0;
    unsigned __int64 unk1d8;
    unsigned __int64 unk1e0;
    unsigned __int64 unk1e8;
    unsigned __int64 unk1f0;
    unsigned __int64 unk1f8;
    unsigned __int64 unk200;
    unsigned __int64 unk208;
    unsigned __int64 unk210;
    unsigned __int64 unk218;
    unsigned __int64 unk220;
    unsigned __int64 unk228;
    unsigned __int64 unk230;
    unsigned __int64 unk238;
    unsigned __int64 unk240;
    unsigned __int64 unk248;
    unsigned __int64 unk250;
    unsigned __int64 unk258;
    unsigned __int64 unk260;
    unsigned __int64 unk268;
    unsigned __int64 unk270;
    unsigned __int64 unk278;
    unsigned __int64 unk280;
    unsigned __int64 unk288;
    unsigned __int64 unk290;
    unsigned __int64 unk298;
    unsigned __int64 unk2a0;
    unsigned __int64 unk2a8;
    unsigned __int64 unk2b0;
    unsigned __int64 unk2b8;
    unsigned __int64 unk2c0;
    unsigned __int64 unk2c8;
    unsigned __int64 unk2d0;
    unsigned __int64 unk2d8;
    unsigned __int64 unk2e0;
    unsigned __int64 unk2e8;
    unsigned __int64 unk2f0;
    unsigned __int64 unk2f8;
    unsigned __int64 unk300;
    unsigned __int64 unk308;
    unsigned __int64 unk310;
    unsigned __int64 unk318;
    unsigned __int64 unk320;
    unsigned __int64 unk328;
    unsigned __int64 unk330;
    unsigned __int64 unk338;
    unsigned __int64 unk340;
    unsigned __int64 unk348;
    unsigned __int64 unk350;
    unsigned __int64 unk358;
    unsigned __int64 unk360;
    unsigned __int64 unk368;
    unsigned __int64 unk370;
    unsigned __int64 unk378;
    unsigned __int64 unk380;
    unsigned __int64 unk388;
    unsigned __int64 unk390;
    unsigned __int64 unk398;
    Binary_141bd89b0* binary;
};
struct BSLODTriShape {
    unsigned __int64 unk000;
    unsigned __int64 unk008;
    unsigned __int64 unk010;
    unsigned __int64 unk018;
    unsigned __int64 unk020;
    unsigned __int64 unk028;
    unsigned __int64 unk030;
    unsigned __int64 unk038;
    unsigned __int64 unk040;
    unsigned __int64 unk048;
    unsigned __int64 unk050;
    unsigned __int64 unk058;
    unsigned __int64 unk060;
    unsigned __int64 unk068;
    unsigned __int64 unk070;
    unsigned __int64 unk078;
    unsigned __int64 unk080;
    unsigned __int64 unk088;
    unsigned __int64 unk090;
    unsigned __int64 unk098;
    unsigned __int64 unk0a0;
    unsigned __int64 unk0a8;
    unsigned __int64 unk0b0;
    unsigned __int64 unk0b8;
    unsigned __int64 unk0c0;
    unsigned __int64 unk0c8;
    unsigned __int64 unk0d0;
    unsigned __int64 unk0d8;
    unsigned __int64 unk0e0;
    unsigned __int64 unk0e8;
    unsigned __int64 unk0f0;
    unsigned __int64 unk0f8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned int value150, value154, value158;
    void FUN_141bc9db0(Stream_141bd89b0*);
    void FUN_141bd89b0(Stream_141bd89b0*);
};
void BSLODTriShape::FUN_141bd89b0(Stream_141bd89b0* stream) {
    FUN_141bc9db0(stream);
    Binary_141bd89b0* binary=stream->binary;
    binary->position += binary->Transfer(&value150, 12);
}
}   // namespace f4m_141bd89b0

// @f4 0x141bd8a00
namespace f4m_141bd8a00 {
void FUN_141bc9dc0();

void FUN_141bd8a00(void)
{
    FUN_141bc9dc0();
    return;
}
}   // namespace f4m_141bd8a00

// @f4 0x141bd8a10
namespace f4m_141bd8a10 {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// The engine's heap.  src: reasoned name
struct MemoryManager {
    char unknown000[1];
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state) throw();
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// The object's base part; its constructor is the shared one.  src: reasoned name
struct ObjectBase141bca4a0 {
    void** vtable;
    char unknown008[0x158];
};

void FUN_141bca4a0(ObjectBase141bca4a0* base) throw();

// src: RTTI BSLODTriShape
extern void* DAT_142e1b428[];

// src: RTTI BSLODTriShape
struct BSLODTriShape : ObjectBase141bca4a0 {
    BSLODTriShape()
    {
        FUN_141bca4a0(this);
        vtable = DAT_142e1b428;
    }
};

// Sets the thread's allocation context for a scope.  src: reasoned name
struct ContextScope {
    uint32_t saved;
    explicit ContextScope(uint32_t id) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
    ~ContextScope() { DAT_146a8c9c0 = saved; }
};

// Creates a BSLODTriShape (16-byte aligned) with the thread context set to 0x3b.
BSLODTriShape* FUN_141bd8a10()
{
    ContextScope scope(0x3b);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(BSLODTriShape), 0x10, true);
    if (memory)
        return new (memory) BSLODTriShape();
    return nullptr;
}
}   // namespace f4m_141bd8a10

// @f4 0x141bd8ac0
namespace f4m_141bd8ac0 {
extern "C" void FUN_141bca440(void* self);
extern "C" void* DAT_142e1b428;

struct BSLODTriShape_141bd8ac0 {
    void* vtable;
    uint8_t unk008[0x148];
    uint32_t unk150;
    uint32_t unk154;
    uint32_t unk158;
};

extern "C" BSLODTriShape_141bd8ac0* FUN_141bd8ac0(BSLODTriShape_141bd8ac0* self, uint32_t* unused, uint32_t* src)
{
    FUN_141bca440(self);
    self->vtable = &DAT_142e1b428;
    self->unk150 = src[0];
    self->unk154 = src[1];
    self->unk158 = src[2];
    return self;
}
}   // namespace f4m_141bd8ac0

// @f4 0x141bd8b10
namespace f4m_141bd8b10 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e1b428[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141bd8b10();
};
// Base class constructor.
void FUN_141bca4a0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141bd8b10()
{
    FUN_141bca4a0(this);
    vftable = DAT_142e1b428;
    return this;
}
}   // namespace f4m_141bd8b10

// @f4 0x141bd8b40
namespace f4m_141bd8b40 {
struct ValueTable
{
    uint8_t m_auGap00[0x150];
    uint32_t m_auValues[1];  // 0x150
};

int FUN_141bd8b40(const ValueTable* table, uint32_t flags)
{
    int sum = 0;
    if ((flags & 0x80) > 0)
    {
        uint32_t count = flags & ~0x80u;
        for (uint32_t i = 0; i < count; ++i)
            sum += table->m_auValues[i];
    }
    return sum * 3;
}
}   // namespace f4m_141bd8b40

// @f4 0x141bd8bd0
namespace f4m_141bd8bd0 {
void FUN_141bd8cc0();

void FUN_141bd8bd0(void)
{
    FUN_141bd8cc0();
    return;
}
}   // namespace f4m_141bd8bd0

// @f4 0x141bd8be0
namespace f4m_141bd8be0 {
// src: PC_PDB_2019 0x141bd8be0
class NiSkinPartition
{
public:
    bool GetLevelActive(unsigned int partitionLevel, unsigned int lod);
};

class NiSkinInstance
{
public:
    unsigned char baseAndSkinData[24];
    NiSkinPartition* skinPartition;
};

class NiTriShape
{
protected:
    unsigned char geometryState[312];
    NiSkinInstance* skinInstance;
    unsigned char remainingState[16];
};

class BSLODTriShape : public NiTriShape
{
public:
    bool GetRenderable(unsigned int auiLODMode, unsigned int auiFadeLOD, bool abMeshLODFade);
    unsigned int GetNumPrimitivesAtLodMode(unsigned int auiLODMode) const;

private:
    unsigned int uiNumPrimitivesA[3];
};

bool BSLODTriShape::GetRenderable(unsigned int auiLODMode, unsigned int auiFadeLOD, bool abMeshLODFade)
{
    const unsigned int partitionFlag = 1u << 7;
    bool renderable = true;
    bool active;
    if (skinInstance)
        active = skinInstance->skinPartition->GetLevelActive((auiLODMode >> 7) & 1u, auiLODMode & ~partitionFlag);
    else
        active = GetNumPrimitivesAtLodMode(auiLODMode) != 0;

    bool fadeActive = abMeshLODFade;
    if (abMeshLODFade)
    {
        if (skinInstance)
            fadeActive = skinInstance->skinPartition->GetLevelActive((auiFadeLOD >> 7) & 1u, auiFadeLOD & ~partitionFlag);
        else
            fadeActive = GetNumPrimitivesAtLodMode(auiFadeLOD) != 0;
    }
    if (!active && !fadeActive)
        renderable = false;
    return renderable;
}
}   // namespace f4m_141bd8be0

// @f4 0x141bd8cc0
namespace f4m_141bd8cc0 {
class BSLODTriShape {
public:
    unsigned int GetNumPrimitivesAtLodMode(unsigned int mode) const;
    char geometry[0x150];
    unsigned int lodSizes[3];
};

// src: PC_PDB_2019 0x141bd8cc0
unsigned int BSLODTriShape::GetNumPrimitivesAtLodMode(unsigned int mode) const {
    unsigned int count = 0;
    if ((mode & 0x80u) > 0u) {
        count = lodSizes[mode & ~0x80u];
    } else {
        for (unsigned int i = 0; i < mode; ++i)
            count += lodSizes[i];
    }
    return count;
}
}   // namespace f4m_141bd8cc0

// @f4 0x141bd8d70
namespace f4m_141bd8d70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);
void FUN_141bca470(void*, int);

void* FUN_141bd8d70(void* apArg1, int apArg2)
{
    FUN_141bca470(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141bd8d70

// @f4 0x141bd8dd0
namespace f4m_141bd8dd0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a628;

class BSLODTriShape {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSLODTriShape::GetRTTI() const
{
    return &DAT_145c0a628;
}
}   // namespace f4m_141bd8dd0

// @f4 0x141bd8f90
namespace f4m_141bd8f90 {
void FUN_141b94a50();

void FUN_141bd8f90(void)
{
    FUN_141b94a50();
    return;
}
}   // namespace f4m_141bd8f90

// @f4 0x141bd8fa0
namespace f4m_141bd8fa0 {
void FUN_141b94a60();

void FUN_141bd8fa0(void)
{
    FUN_141b94a60();
    return;
}
}   // namespace f4m_141bd8fa0

// @f4 0x141bd8fb0
namespace f4m_141bd8fb0 {
// src: PC_PDB_2019 0x141bd8fb0
class Writer{public:virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void slot4();virtual void slot5();virtual size_t Write(const void*,unsigned);size_t written;};
class NiStream{public:void*f0;void*f8;void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void*f40;void*f48;void*f50;void*f58;void*f60;void*f68;void*f70;void*f78;void*f80;void*f88;void*f90;void*f98;void*fa0;void*fa8;void*fb0;void*fb8;void*fc0;void*fc8;void*fd0;void*fd8;void*fe0;void*fe8;void*ff0;void*ff8;void*f100;void*f108;void*f110;void*f118;void*f120;void*f128;void*f130;void*f138;void*f140;void*f148;void*f150;void*f158;void*f160;void*f168;void*f170;void*f178;void*f180;void*f188;void*f190;void*f198;void*f1a0;void*f1a8;void*f1b0;void*f1b8;void*f1c0;void*f1c8;void*f1d0;void*f1d8;void*f1e0;void*f1e8;void*f1f0;void*f1f8;void*f200;void*f208;void*f210;void*f218;void*f220;void*f228;void*f230;void*f238;void*f240;void*f248;void*f250;void*f258;void*f260;void*f268;void*f270;void*f278;void*f280;void*f288;void*f290;void*f298;void*f2a0;void*f2a8;void*f2b0;void*f2b8;void*f2c0;void*f2c8;void*f2d0;void*f2d8;void*f2e0;void*f2e8;void*f2f0;void*f2f8;void*f300;void*f308;void*f310;void*f318;void*f320;void*f328;void*f330;void*f338;void*f340;void*f348;void*f350;void*f358;void*f360;void*f368;void*f370;void*f378;void*f380;void*f388;void*f390;void*f398; Writer*writer;};
inline void WriteBytes(NiStream&stream,const void*data,unsigned n){Writer*writer=stream.writer;writer->written+=writer->Write(data,n);}
class NiObject{public:virtual void SaveBinary(NiStream&);void*f8;};
class NiAdditionalGeometryData:public NiObject{public:class NiAGDDataStream{public:unsigned field0,field4,field8;void SaveBinary(NiStream&);};class NiAGDDataBlock{public:unsigned field0,field4;void*data;void*field10;void SaveBinary(NiStream&,NiAGDDataStream*,unsigned,unsigned short);};unsigned m_uiRevID;unsigned short m_usVertexCount;unsigned char m_uiDataStreamCount;bool bIsBSPackedAGD;NiAGDDataStream*m_pkDataStreamEntries;NiAGDDataBlock DataBlock;virtual void SaveBinary(NiStream&);};
void NiAdditionalGeometryData::SaveBinary(NiStream&kStream){NiObject::SaveBinary(kStream);WriteBytes(kStream,&m_usVertexCount,2);unsigned count=m_uiDataStreamCount;WriteBytes(kStream,&count,4);for(unsigned i=0;i<m_uiDataStreamCount;++i)m_pkDataStreamEntries[i].SaveBinary(kStream);count=1;WriteBytes(kStream,&count,4);bool present=DataBlock.data!=0;WriteBytes(kStream,&present,1);if(present)DataBlock.SaveBinary(kStream,m_pkDataStreamEntries,m_uiDataStreamCount,m_usVertexCount);}
}   // namespace f4m_141bd8fb0
