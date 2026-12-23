// src/f4staging/f4blk_142110000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include <atomic>
#include <new>
#include "Setting.h"
#include <string.h>

// @f4 0x142114030
namespace f4m_142114030 {
extern void* DAT_145aa46f8;

void* FUN_14211ce70(void* manager, int a, int b, int c, int d, float e, int f);
void* FUN_14204c750();
void FUN_14204fd90(void* menu, void* arg);

struct Counter_142114030
{
    char pad[0x50];
    uint32_t count;

    void FUN_142114030();
};

void Counter_142114030::FUN_142114030()
{
    if (count != 0) {
        --count;
        if (count == 0) {
            void* arg = FUN_14211ce70(DAT_145aa46f8, 1, 0, -1, -1, 0.0f, 0);
            FUN_14204fd90(FUN_14204c750(), arg);
        }
    }
}
}   // namespace f4m_142114030

// @f4 0x1421140b0
namespace f4m_1421140b0 {
struct Object;

struct Object
{
	char pad00[0x4c];
	float f4c;
};

extern float DAT_143867450;

void FUN_1421140b0(Object* apThis)
{
	float v0 = DAT_143867450;
	apThis->f4c = v0;
}
}   // namespace f4m_1421140b0

// @f4 0x1421140d0
namespace f4m_1421140d0 {
struct Event_1421140d0;
struct Queue_1421140d0;
struct Factory_1421140d0;

Event_1421140d0* FUN_14211ce70(Factory_1421140d0* factory, int type, int flags, int x, int y, float value, int extra);
Queue_1421140d0* FUN_14204c750();
void FUN_14204fd90(Queue_1421140d0* queue, Event_1421140d0* event);
extern Factory_1421140d0* DAT_145aa46f8;

static inline int ClampToMargins(int value, int minimum, int maximum, float lowMargin, float highMargin)
{
    int range = maximum - minimum;
    int high = (int)((float)maximum - (float)range * highMargin);
    int low = (int)((float)range * lowMargin + (float)minimum);
    if (value > high)
        return high;
    if (value < low)
        return low;
    return value;
}

struct Cursor_1421140d0
{
    char pad00[0x24];
    int x;                      // 0x24
    int y;                      // 0x28
    int minX;                   // 0x2c
    int minY;                   // 0x30
    int maxX;                   // 0x34
    int maxY;                   // 0x38
    float lowMarginX;           // 0x3c
    float highMarginX;          // 0x40
    float lowMarginY;           // 0x44
    float highMarginY;          // 0x48
    char pad4c[0x50 - 0x4c];
    uint32_t listenerCount;     // 0x50

    void FUN_1421140d0(int newX, int newY);
};

void Cursor_1421140d0::FUN_1421140d0(int newX, int newY)
{
    x = ClampToMargins(newX, minX, maxX, lowMarginX, highMarginX);
    y = ClampToMargins(newY, minY, maxY, lowMarginY, highMarginY);
    if (listenerCount > 0)
    {
        Event_1421140d0* event = FUN_14211ce70(DAT_145aa46f8, 1, 0, x, y, 0.0f, 0);
        FUN_14204fd90(FUN_14204c750(), event);
    }
}
}   // namespace f4m_1421140d0

// @f4 0x1421142b0
namespace f4m_1421142b0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern void* DAT_145a67210;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// Singleton holder: clears the instance pointer when destroyed.
struct CursorSingleton_1421142b0
{
    ~CursorSingleton_1421142b0() { DAT_145a67210 = 0; }
};

// src: RTTI
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser() {}
    uint64_t pad2;
};

// src: RTTI
class MenuCursor : public CursorSingleton_1421142b0
{
public:
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }

    virtual ~MenuCursor() {}

    void* FUN_1421142b0(uint32_t flags);

    uint64_t pad08;                 // 0x08
    BSInputEventUser inputUser;     // 0x10
};

void* MenuCursor::FUN_1421142b0(uint32_t flags)
{
    this->MenuCursor::~MenuCursor();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1421142b0

// @f4 0x142114320
namespace f4m_142114320 {
void FUN_141b41ca0(void*);

void* FUN_142114320(void* apArg1)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 0) = 0;
    *(int*)((uint8_t*)apArg1 + 8) = 0;
    FUN_141b41ca0((uint8_t*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_142114320

// @f4 0x142114350
namespace f4m_142114350 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern Object2* DAT_1458de410;
void* FUN_141b41e60(void*);
void* FUN_141b41e70(void*, int);
int FUN_141b42170(void*);
void* FUN_1422e5de0(void*, Object*);

void FUN_142114350(Object* apArg1)
{
    int result;
    void* result2;
    Object3* value3;
    void* result3;
    void* result4;
    void* result5;
    Object3* value7;
    void* result6;
    if (apArg1->m0 == 0)
    {
        result = FUN_141b42170(&apArg1->m10);
        if (result == 0)
        {
            goto L_38;
        }
    }
    result2 = FUN_1422e5de0(DAT_1458de410->m28, apArg1);
    L_38: ;
    if (apArg1->m0 != 0)
    {
        value3 = apArg1->m0;
        apArg1->m0 = 0;
        long count0 = _InterlockedDecrement((long*)&value3->m8);
        if (count0 == 0)
        {
            result3 = value3->vf1();
        }
    }
    result4 = FUN_141b41e70(&apArg1->m10, 0);
    result5 = FUN_141b41e60(&apArg1->m10);
    if (apArg1->m0 != 0)
    {
        value7 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            result6 = value7->vf1();
        }
    }
}
}   // namespace f4m_142114350

// @f4 0x1421143f0
namespace f4m_1421143f0 {
extern "C" int FUN_141b42170(void* self);
extern "C" void FUN_1422e5de0(void* globalData, void* self);
extern "C" void FUN_141b41e70(void* self, const char* str);
extern "C" void* DAT_1458de410;

struct RefObj_1421143f0 {
    void** vtable;
    volatile long refCount;
};

struct Cls_1421143f0 {
    RefObj_1421143f0* ptr;
    uint8_t unk08[8];
    uint8_t bsfixedstring[0x10];
};

extern "C" void FUN_1421143f0(Cls_1421143f0* self)
{
    if (self->ptr == nullptr) {
        if (FUN_141b42170(&self->bsfixedstring) == 0) {
            goto cleanup;
        }
    }
    {
        void* global = DAT_1458de410;
        FUN_1422e5de0(*reinterpret_cast<void**>(static_cast<uint8_t*>(global) + 0x28), self);
    }
cleanup:
    {
        RefObj_1421143f0* obj = self->ptr;
        if (obj != nullptr) {
            self->ptr = nullptr;
            if (_InterlockedDecrement(&obj->refCount) == 0) {
                typedef void (*DtorFn)(RefObj_1421143f0*);
                DtorFn dtor = reinterpret_cast<DtorFn>(obj->vtable[1]);
                dtor(obj);
            }
        }
    }
    FUN_141b41e70(&self->bsfixedstring, nullptr);
}
}   // namespace f4m_1421143f0

// @f4 0x142114450
namespace f4m_142114450 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object3* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


extern Object2* DAT_1458de410;
void* FUN_141b41e70(void*, int);
int FUN_141b42170(void*);
bool FUN_1422e5ad0(void*, Object*);
void* FUN_1422e5de0(void*, Object*);

bool FUN_142114450(Object* apArg1, Object4* apArg2)
{
    int result;
    void* __restrict result2;
    Object3* value3;
    long result3;
    void* result4;
    void* result5;
    void* value7;
    Object3* value8;
    void* result6;
    if ((void*)apArg1->m0 != (void*)apArg2)
    {
        if (apArg1->m0 == 0)
        {
            result = FUN_141b42170(&apArg1->m10);
            if (0 == result)
            {
                goto L_46;
            }
        }
        result2 = FUN_1422e5de0(DAT_1458de410->m28, apArg1);
        L_46: ;
        if (apArg1->m0 != 0)
        {
            value3 = apArg1->m0;
            apArg1->m0 = 0;
            result3 = _InterlockedExchangeAdd((long*)&value3->m8, -1);
            if ((result3 - 1) == 0)
            {
                result4 = value3->vf1();
            }
        }
        result5 = FUN_141b41e70(&apArg1->m10, 0);
        if ((void*)apArg1->m0 != (void*)apArg2)
        {
            value8 = apArg1->m0;
            if (0 != apArg2)
            {
                value7 = apArg1->m0;
                _InterlockedIncrement((long*)&apArg2->m8);
                value8 = (Object3*)value7;
            }
            (&apArg1->m0)[0] = (Object3*)apArg2;
            if (0 != value8)
            {
                long count0;
                count0 = _InterlockedDecrement((long*)&value8->m8);
                if (count0 == 0)
                {
                    result6 = value8->vf1();
                }
            }
        }
        if (apArg1->m0 != 0)
        {
            auto t1 = DAT_1458de410->m28;
            return FUN_1422e5ad0(t1, apArg1);
        }
    }
    return false;
}
}   // namespace f4m_142114450

// @f4 0x142114530
namespace f4m_142114530 {
uint64_t FUN_141b41ed0(uint64_t);
uint64_t FUN_1422e5ad0(uint64_t, uint64_t);

extern uint64_t DAT_1458de410;

uint64_t FUN_142114530(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = static_cast<uint32_t>(arg3);
    FUN_141b41ed0((arg1 + 16));
    const uint64_t value3 = DAT_1458de410;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + 0x28);
    return FUN_1422e5ad0(value4, arg1);
}
}   // namespace f4m_142114530

// @f4 0x142114570
namespace f4m_142114570 {
struct Object_142114570
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_142114570(const Object_142114570* object)
{
    return object->value;
}
}   // namespace f4m_142114570

// @f4 0x142114580
namespace f4m_142114580 {
struct NiTexture;

struct NiTextureVtbl
{
    void* unk00;
    void (*Release)(NiTexture* texture);
};

struct NiTexture
{
    NiTextureVtbl* vtbl;
    long refCount;
};

class BSScaleformExternalTexture
{
public:
    bool LoadPNG(BSFixedString const& arTexturePath);

    NiTexture* spGamebryoTexture;
    uint32_t uiRenderTarget;
    BSFixedString TexturePath;
};

class BSScaleformImageLoader
{
public:
    void RemoveTexture(BSScaleformExternalTexture& texture);
    bool AddTexture(BSScaleformExternalTexture& texture);
};

struct BSScaleformImageLoaderHolder
{
    uint8_t pad00[0x28];
    BSScaleformImageLoader* loader;
};

extern BSScaleformImageLoaderHolder* DAT_1458de410;

uint32_t FUN_141b42170(const BSFixedString* str);
BSFixedString& FUN_141b41e70(BSFixedString* str, const char* text);
BSFixedString& FUN_141b41ed0(BSFixedString* str, const BSFixedString& other);

// src: PC_PDB_2019 0x142114580
bool BSScaleformExternalTexture::LoadPNG(BSFixedString const& arTexturePath)
{
    if (spGamebryoTexture != nullptr || FUN_141b42170(&TexturePath) != 0)
        DAT_1458de410->loader->RemoveTexture(*this);

    NiTexture* texture = spGamebryoTexture;
    if (texture != nullptr)
    {
        spGamebryoTexture = nullptr;
        long count0 = _InterlockedDecrement(&texture->refCount);
        if (count0 == 0)
            texture->vtbl->Release(texture);
    }

    FUN_141b41e70(&TexturePath, nullptr);
    FUN_141b41ed0(&TexturePath, arTexturePath);

    BSScaleformImageLoaderHolder* holder = DAT_1458de410;
    BSScaleformImageLoader* loader = holder->loader;
    return loader->AddTexture(*this);
}
}   // namespace f4m_142114580

// @f4 0x142114620
namespace f4m_142114620 {
extern "C" {
    extern void FUN_141b41fe0(void* rcx);
}

extern "C" void FUN_142114620(void* rcx)
{
    void* vtable = *(void**)rcx;

    if (vtable != nullptr)
    {
        void* adjusted_ptr = (uint8_t*)vtable + 0x10;
        FUN_141b41fe0(adjusted_ptr);
    }
    else
    {
        void* fallback_ptr = (uint8_t*)rcx + 0x10;
        FUN_141b41fe0(fallback_ptr);
    }
}
}   // namespace f4m_142114620

// @f4 0x142114640
namespace f4m_142114640 {
// mov rax, qword ptr [rcx + 0x28]. // src: reasoned name

void* FUN_142114640(void* self, void* a2)
{
    return *(void**)((char*)self + 0x28);
}
}   // namespace f4m_142114640

// @f4 0x142114650
namespace f4m_142114650 {
extern "C" void* DAT_142d274a0;
extern "C" void* DAT_142eb9710;
extern "C" uint32_t DAT_1465774a4;

struct Cls_142114650 {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

extern "C" Cls_142114650* FUN_142114650(Cls_142114650* self)
{
    void* vt1 = &DAT_142d274a0;
    void* vt2 = &DAT_142eb9710;
    self->unk10 = 0xc;
    self->vtable = vt1;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk08 = 1;
    DAT_1465774a4 = 0;
    self->vtable = vt2;
    return self;
}
}   // namespace f4m_142114650

// @f4 0x142114690
namespace f4m_142114690 {
struct DispatchObject142114690 { const void* dispatch; };
extern const char DAT_142eb8ff8[];
void FUN_14210ead0(DispatchObject142114690* self);

void FUN_142114690(DispatchObject142114690* self)
{
    self->dispatch = DAT_142eb8ff8;
    FUN_14210ead0(self);
}
}   // namespace f4m_142114690

// @f4 0x1421146b0
namespace f4m_1421146b0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3(void*, int, int, int);
};

extern __declspec(thread) int DAT_146a8c9c0;

void FUN_1421146b0(Object* apArg1, void* apArg2, int apArg3, int apArg4)
{
    int value = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x43;
    apArg1->vf3(apArg2, 0, apArg3, apArg4);
    DAT_146a8c9c0 = value;
}
}   // namespace f4m_1421146b0

// @f4 0x142114710
namespace f4m_142114710 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_142114710();
};

int BGSActionData::FUN_142114710() {
    return 0;
}
}   // namespace f4m_142114710

// @f4 0x142114aa0
namespace f4m_142114aa0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_142114aa0
{
    explicit ScopedMemoryContext_142114aa0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_142114aa0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

namespace BSResource
{
    class Location;
    class IEntryDB
    {
    public:
        virtual void v0();
    };

    void GetLocationRoot(Location*& arpRoot, bool abCreate) throw();
    void RegisterDBForExtension(unsigned int auiExt, IEntryDB* apDB) throw();

    template <class Traits>
    class EntryDB : public IEntryDB
    {
    public:
        EntryDB() throw();
        char pad[0xf8];
        Location* pRoot;            // 0x100
    };
}

namespace ScaleformFile { struct DBTraits; }

extern BSResource::EntryDB<ScaleformFile::DBTraits>* DAT_146577f78;   // EntryDB<DBTraits>::pinstance
extern char DAT_146577f80[0x108];                                    // cBuffer
extern unsigned int DAT_146577f5c;
extern unsigned int DAT_146577f6c;

class BSScaleformFileOpener
{
public:
    static void InitSDM();
};

// src: PC_PDB_2019 0x142114aa0
void BSScaleformFileOpener::InitSDM()
{
    ScopedMemoryContext_142114aa0 memoryContext(0x44);
    BSResource::Location* proot = 0;
    BSResource::GetLocationRoot(proot, false);
    if (!DAT_146577f78)
        DAT_146577f78 = new (DAT_146577f80) BSResource::EntryDB<ScaleformFile::DBTraits>();
    DAT_146577f78->pRoot = proot;
    BSResource::RegisterDBForExtension(DAT_146577f5c, DAT_146577f78);
    BSResource::RegisterDBForExtension(DAT_146577f6c, DAT_146577f78);
}
}   // namespace f4m_142114aa0

// @f4 0x142114b50
namespace f4m_142114b50 {
extern __declspec(thread) int DAT_146a8c9c0;
extern void* DAT_146577f78;
void FUN_1421180f0(void*, int);

void FUN_142114b50(unsigned char apArg1)
{
    int value = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x43;
    FUN_1421180f0(DAT_146577f78, apArg1);
    DAT_146a8c9c0 = value;
}
}   // namespace f4m_142114b50

// @f4 0x142114ba0
namespace f4m_142114ba0 {
// Extension ids registered for the Scaleform file database.
extern uint32_t DAT_146577f6c;
extern uint32_t DAT_146577f5c;
// The Scaleform file database instance.
extern uint8_t* DAT_146577f78;

struct IEntryDB;

bool FUN_141b7d3d0(uint32_t extensionId, IEntryDB*& removedDatabase);
void FUN_142115480(void* bucketQueue, uint8_t** releaseContext);

struct AllocationContextScope
{
    uint32_t previous;
    void Enter(uint32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

// Unregisters the Scaleform file database and flushes its pending entry queue.
void FUN_142114ba0()
{
    IEntryDB* removedDatabase;
    FUN_141b7d3d0(DAT_146577f6c, removedDatabase);
    FUN_141b7d3d0(DAT_146577f5c, removedDatabase);

    AllocationContextScope scope;
    scope.Enter(0x43);
    uint8_t* database = DAT_146577f78 + 0x100;
    void* bucketQueue = database + 0x880;
    for (size_t pass = 2; pass != 0; --pass)
        FUN_142115480(bucketQueue, &database);
    scope.Leave();
}
}   // namespace f4m_142114ba0

// @f4 0x142114c40
namespace f4m_142114c40 {
extern uint64_t DAT_146577f78;
extern void FUN_141b6d300(uint64_t, uint64_t);
extern uint64_t FUN_141b6f0e0(uint64_t, uint64_t);

void FUN_142114c40(uint64_t argument1)
{
  uint64_t value1;
  uint64_t value2;
  uint8_t buffer18 [16];

  value1 = DAT_146577f78;
  value2 = FUN_141b6f0e0((uint64_t)(buffer18), (uint64_t)(argument1));
  FUN_141b6d300((uint64_t)(value1), (uint64_t)(value2));
  return;
}
}   // namespace f4m_142114c40

// @f4 0x142114cc0
namespace f4m_142114cc0 {
namespace BSResource {

struct FileID_142114cc0 {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct ID_142114cc0 : public FileID_142114cc0 {
    uint32_t uiDir;
};

struct Entry_142114cc0 {
    ID_142114cc0 id;
    volatile long refCount;
    uint64_t pad10;
    void* pData18;
    void* pData20;
    uint32_t uiFlags28;
    uint32_t pad2c;
};

struct VolInt_142114cc0 {
    volatile long v;
    explicit VolInt_142114cc0(long x) : v(x) {}
};

} // namespace BSResource

extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

extern uint32_t DAT_1438676c0;
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

extern BSResource::Entry_142114cc0* FUN_142117a90(void* self, const BSResource::ID_142114cc0& arID);
extern void FUN_142119870(void* self);
extern BSResource::Entry_142114cc0** FUN_14211a1e0(void* self, const BSResource::ID_142114cc0& arID, void* sentinel);
extern void* FUN_141b0efd0(void* memMgr, uint64_t size, uint32_t align, bool aligned);
extern void FUN_141b0f450(void* memMgr, uint32_t* fence);
extern void FUN_141b6cfb0(void* entry, const BSResource::ID_142114cc0& arID);
extern void* FUN_141b7db90(uint32_t size);
extern void FUN_141b7dbe0(void* ptr);

namespace BSResource {

struct REntryCache_142114cc0 {
    volatile long lock;
    uint32_t pad04;
    Entry_142114cc0** pTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint32_t uiGrowThreshold;
    uint32_t uiTotalAllocated;

    void LockRead(uint32_t& spins) {
        int32_t cur = lock & 0x7FFFFFFF;
        VolInt_142114cc0 expected(cur);
        VolInt_142114cc0 desired(cur + 1);
        long prev = _InterlockedCompareExchange(&lock, desired.v, expected.v);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            VolInt_142114cc0 exp2(cur);
            VolInt_142114cc0 des2(cur + 1);
            prev = _InterlockedCompareExchange(&lock, des2.v, exp2.v);
        }
    }

    bool UpgradeToWrite(uint32_t& spins) {
        VolInt_142114cc0 desired((long)0x80000000);
        VolInt_142114cc0 expected(1);
        bool ok = (_InterlockedCompareExchange(&lock, desired.v, expected.v) == 1);
        if (!ok) {
            _InterlockedDecrement(&lock);
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        } else {
            _mm_mfence();
        }
        return ok;
    }

    void UnlockWrite() {
        VolInt_142114cc0 zero(0);
        _mm_mfence();
        _InterlockedExchange(&lock, zero.v);
    }

    static void InsertIntoTable(Entry_142114cc0** table, uint32_t cap, Entry_142114cc0* entry) {
        uint32_t mask = cap - 1;
        uint32_t idx = entry->id.uiFile & mask;
        uint32_t probes = mask;
        do {
            if (!table[idx]) {
                table[idx] = entry;
                probes = 1;
            } else {
                idx = (idx * 5 + 1) & mask;
            }
        } while (--probes != 0);
    }

    Entry_142114cc0* Acquire(const ID_142114cc0& arID, void (&arFunctor)(const Entry_142114cc0&));
};

// Acquires or creates a cached resource entry by ID, growing or purging tombstones as needed.
// src: PC_PDB_2019 0x142114cc0
Entry_142114cc0* REntryCache_142114cc0::Acquire(const ID_142114cc0& arID, void (&arFunctor)(const Entry_142114cc0&)) {
    Entry_142114cc0* pEntry = 0;
    struct { uint32_t n; } uiSpins = { 0 };

    do {
        LockRead(uiSpins.n);
        Entry_142114cc0** ppSlot = FUN_14211a1e0(this, arID, &DAT_1438676c0);
        if (ppSlot) {
            Entry_142114cc0* pFound = *ppSlot;
            uint32_t bTombstone = (pFound == (Entry_142114cc0*)&DAT_1438676c0);
            if (!bTombstone && pFound) {
                _InterlockedIncrement(&pFound->refCount);
                pEntry = pFound;
                _mm_mfence();
                _InterlockedDecrement(&lock);
                continue;
            }
            if (uiCount + 1 < uiGrowThreshold) {
                if (UpgradeToWrite(uiSpins.n)) {
                    pEntry = FUN_142117a90(this, arID);
                    arFunctor(*pEntry);
                    if (uiCapacity > 0x20 && uiTombstones > (uiCapacity >> 1)) {
                        FUN_142119870(this);
                        InsertIntoTable(pTable, uiCapacity, pEntry);
                        ++uiCount;
                        ++uiTotalAllocated;
                    } else {
                        *ppSlot = pEntry;
                        uiTombstones -= bTombstone;
                        ++uiCount;
                        ++uiTotalAllocated;
                    }
                    UnlockWrite();
                }
                continue;
            }
        }

        if (UpgradeToWrite(uiSpins.n)) {
            uint32_t oldCap = uiCapacity;
            uint32_t newCap = oldCap + oldCap;
            Entry_142114cc0** newTable = (Entry_142114cc0**)FUN_141b7db90(newCap * 8);
            memset(newTable, 0, (size_t)newCap * 8);
            for (uint32_t i = 0; i < uiCapacity; ++i) {
                Entry_142114cc0* e = pTable[i];
                if (e && e != (Entry_142114cc0*)&DAT_1438676c0) {
                    InsertIntoTable(newTable, newCap, e);
                }
            }
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            Entry_142114cc0* e = (Entry_142114cc0*)FUN_141b0efd0(DAT_1438cc980, sizeof(Entry_142114cc0), 0, false);
            if (e) {
                FUN_141b6cfb0(e, arID);
                e->pData18 = 0;
                e->pData20 = 0;
                e->uiFlags28 = 0;
                pEntry = e;
            } else {
                pEntry = 0;
            }
            arFunctor(*pEntry);
            InsertIntoTable(newTable, newCap, pEntry);
            FUN_141b7dbe0(pTable);
            uiCapacity = newCap;
            pTable = newTable;
            uiTombstones = 0;
            uint32_t newThresh = (newCap * 2) / 3;
            if (newThresh < 16) {
                newThresh = 16;
            }
            ++uiCount;
            ++uiTotalAllocated;
            uiGrowThreshold = newThresh;
            UnlockWrite();
        }
    } while (!pEntry);

    return pEntry;
}

} // namespace BSResource
}   // namespace f4m_142114cc0
