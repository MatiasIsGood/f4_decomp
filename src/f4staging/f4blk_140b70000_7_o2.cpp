// src/f4staging/f4blk_140b70000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x140b77080
namespace f4m_140b77080 {
extern void* DAT_142d20a18[];

void FUN_1420b9c30(void* first, void* second, void* third);

struct Handle_140b77080
{
    void* unk00;                       
    uint32_t flags;                    
    uint32_t unk0C;                    
    void* unk10;                       
    void* unk18;                       
};

struct Object_140b77080
{
    void* vptr;                        
    uint32_t unk08;                    
    uint32_t unk0C;                    
    Handle_140b77080 handle;           
};

Object_140b77080* FUN_140b77080(Object_140b77080* self, Handle_140b77080* source)
{
    self->unk08 = 0;
    (&self->vptr)[0] = DAT_142d20a18;
    Handle_140b77080* handle = &self->handle;
    handle->unk00 = 0;
    handle->flags = source->flags;
    (&handle->unk10)[0] = source->unk10;
    handle->unk18 = source->unk18;
    if ((uint8_t)(source->flags >> 6) & 1)
    {
        void* object = source->unk00;
        handle->unk00 = object;
        FUN_1420b9c30(object, handle, handle->unk10);
    }
    return self;
}
}   // namespace f4m_140b77080

// @f4 0x140b77150
namespace f4m_140b77150 {
// A texture the game gives to Scaleform movies by name.  src: PC_PDB_2019 (class name)
class BSScaleformExternalTexture {
public:
    // src: PC_PDB_2019 (bound names)
    BSScaleformExternalTexture();
    ~BSScaleformExternalTexture();

    void* pad00[3];
};

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // A texture downloaded for the menu.  src: PC_PDB_2019 (class name and layout)
    class DownloadedTextureData {
    public:
        // How the texture is used.  src: PC_PDB_2019 (enum name); values src: reasoned
        enum USAGE {
            kFreed = 3,
        };

        // src: PC_PDB_2019 (bound name)
        DownloadedTextureData();

        BSScaleformExternalTexture _SFTexture;  // +00
        USAGE _Usage;                           // +18
        unsigned int _UserCount;                // +1C
        unsigned int _CurrAge;                  // +20
    };
}

// An empty texture slot, not used by anything.  src: PC_PDB_2019 0x140b77150
ModManager::DownloadedTextureData::DownloadedTextureData() : _Usage(kFreed), _UserCount(0), _CurrAge(0)
{
}
}   // namespace f4m_140b77150

// @f4 0x140b77180
namespace f4m_140b77180 {
struct Object;

struct Member20_Object
{
	char data[0x160];
};

struct Member180_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
	unsigned __int64 u18;
	Member20_Object k20;
	Member180_Object k180;
};

extern void* DAT_142d204d8[];
extern void* DAT_142d204e8[];
void FUN_14256cda0(void*);
void FUN_140b76d20(void*, unsigned __int64);
void FUN_140b778d0(unsigned __int64);

Object* FUN_140b77180(Object* apThis, unsigned int auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	apThis->u8 = auiArg2;
	apThis->u18 = auiArg4;
	apThis->u10 = (unsigned int)auiArg1;
	apThis->u14 = 0x145;
	apThis->pVtable = DAT_142d204d8;
	FUN_14256cda0(&apThis->k20);
	apThis->pVtable = DAT_142d204e8;
	FUN_140b76d20(&apThis->k180, auiArg3);
	FUN_140b778d0(auiArg3);
	return apThis;
}
}   // namespace f4m_140b77180

// @f4 0x140b771f0
namespace f4m_140b771f0 {
void FUN_14256cda0(char*);
extern char DAT_142d204d8[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140b771f0(char* arg0, uint32_t arg1, char* arg2, char* arg3)
{
    *reinterpret_cast<char**>((arg0 + 0x8)) = arg2;
    *reinterpret_cast<uint32_t*>((arg0 + 0x10)) = arg1;
    *reinterpret_cast<uint32_t*>((arg0 + 0x14)) = 0x145;
    *reinterpret_cast<char**>((arg0 + 0x18)) = arg3;
    *reinterpret_cast<char**>(arg0) = DAT_142d204d8;
    FUN_14256cda0((arg0 + 0x20));
    return arg0;
}
}   // namespace f4m_140b771f0

// @f4 0x140b77270
namespace f4m_140b77270 {
extern "C" void FUN_140044040(void* self, const char* str, uint32_t flags);
extern "C" const char DAT_142c4bb83;

struct Src_140b77270 {
    uint8_t unk00[0x50];
    uint32_t unk50;
};

struct Dst_140b77270 {
    uint8_t unk00[0x50];
    uint32_t unk50;
};

extern "C" Dst_140b77270* FUN_140b77270(Dst_140b77270* self, Src_140b77270* src)
{
    const char* empty = &DAT_142c4bb83;

    *reinterpret_cast<void**>(self) = nullptr;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 8) = 0;
    const char* s0 = *reinterpret_cast<const char**>(src);
    FUN_140044040(self, s0 != nullptr ? s0 : empty, 0);

    uint8_t* p10 = reinterpret_cast<uint8_t*>(self) + 0x10;
    *reinterpret_cast<void**>(p10) = nullptr;
    *reinterpret_cast<uint32_t*>(p10 + 8) = 0;
    const char* s1 = *reinterpret_cast<const char**>(reinterpret_cast<uint8_t*>(src) + 0x10);
    FUN_140044040(p10, s1 != nullptr ? s1 : empty, 0);

    uint8_t* p20 = reinterpret_cast<uint8_t*>(self) + 0x20;
    *reinterpret_cast<void**>(p20) = nullptr;
    *reinterpret_cast<uint32_t*>(p20 + 8) = 0;
    const char* s2 = *reinterpret_cast<const char**>(reinterpret_cast<uint8_t*>(src) + 0x20);
    FUN_140044040(p20, s2 != nullptr ? s2 : empty, 0);

    uint8_t* p30 = reinterpret_cast<uint8_t*>(self) + 0x30;
    *reinterpret_cast<void**>(p30) = nullptr;
    *reinterpret_cast<uint32_t*>(p30 + 8) = 0;
    const char* s3 = *reinterpret_cast<const char**>(reinterpret_cast<uint8_t*>(src) + 0x30);
    FUN_140044040(p30, s3 != nullptr ? s3 : empty, 0);

    uint8_t* p40 = reinterpret_cast<uint8_t*>(self) + 0x40;
    *reinterpret_cast<void**>(p40) = nullptr;
    *reinterpret_cast<uint32_t*>(p40 + 8) = 0;
    const char* s4 = *reinterpret_cast<const char**>(reinterpret_cast<uint8_t*>(src) + 0x40);
    FUN_140044040(p40, s4 != nullptr ? s4 : empty, 0);

    self->unk50 = src->unk50;
    return self;
}
}   // namespace f4m_140b77270

// @f4 0x140b77350
namespace f4m_140b77350 {
namespace Scaleform { namespace GFx {
class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectAddRef(Value* val, void* pobj);
    };

    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue())
            AcquireManagedValue(src);
    }

    bool IsManagedValue() const { return (Type >> 6) & 1; }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    union ValueUnion { double NValue; void* pData; const char* pString; } mValue;
    uint64_t DataAux;
};
}}

struct CallbackRefCount
{
    CallbackRefCount() : uiRefCount(0) {}
    uint32_t uiRefCount;
};

namespace ModManager {
class ReportMod_CategoryCallback : public CallbackRefCount
{
public:
    ReportMod_CategoryCallback(const Scaleform::GFx::Value& aReportMod);
    virtual ~ReportMod_CategoryCallback();

    Scaleform::GFx::Value kReportMod;
};

// src: PC_PDB_2019 0x140b77350
ReportMod_CategoryCallback::ReportMod_CategoryCallback(const Scaleform::GFx::Value& aReportMod) : kReportMod(aReportMod)
{
}
}
}   // namespace f4m_140b77350

// @f4 0x140b773b0
namespace f4m_140b773b0 {
// ModManager::ReportMod_ConfirmCallback's constructor: the intrusive reference count is zeroed,
// then the derived vtable is installed and the Scaleform value argument is copied, taking a managed
// reference through its object interface when the value is a managed type.
// src: RTTI (??_7ReportMod_ConfirmCallback@ModManager@@6B@)

struct Value140b773b0;

// Scaleform object interface of a managed value.
struct ObjectInterface140b773b0 {
    void FUN_1420b9c30(Value140b773b0* value, void* data);   // add a reference to the managed object
};

// Scaleform value: object interface, type tag, payload, auxiliary data.
struct Value140b773b0 {
    Value140b773b0(const Value140b773b0& src)
        : objectInterface(0), type(src.type), data(src.data), dataAux(src.dataAux)
    {
        if (src.IsManaged()) {
            objectInterface = src.objectInterface;
            objectInterface->FUN_1420b9c30(this, data.pData);
        }
    }

    bool IsManaged() const { return ((type >> 6) & 1) != 0; }

    ObjectInterface140b773b0* objectInterface;   // 00
    uint32_t type;                               // 08
    union {
        void* pData;
        double number;
        int32_t int32;
        uint32_t uint32;
        bool boolean;
        const char* string;
    } data;                                      // 10
    uint64_t dataAux;                            // 18
};

// Intrusive reference count.
struct RefCounted140b773b0 {
    RefCounted140b773b0() : refCount(0) {}

    uint32_t refCount;   // 00
};

// Reference-counted message-box callback base; the count sits after the vtable pointer.
struct MessageBoxCallback140b773b0 : public RefCounted140b773b0 {
    virtual void Run(uint8_t button) = 0;
};

namespace ModManager {

struct ReportMod_ConfirmCallback : public MessageBoxCallback140b773b0 {
    ReportMod_ConfirmCallback(const Value140b773b0& a_value);
    virtual void Run(uint8_t button);

    Value140b773b0 value;   // 10
};

ReportMod_ConfirmCallback::ReportMod_ConfirmCallback(const Value140b773b0& a_value) : value(a_value) {}


}
}   // namespace f4m_140b773b0

// @f4 0x140b774f0
namespace f4m_140b774f0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_140b774f0(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_140b774f0

// @f4 0x140b77530
namespace f4m_140b77530 {
struct ModManager_DownloadImageRequest;  // ModManager::DownloadImageRequest
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<ModManager::DownloadImageRequest*, BSTArrayHeapAllocator>
struct ModManager_DownloadImageRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140b77530();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void ModManager_DownloadImageRequestPtrArray::FUN_140b77530()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140b77530

// @f4 0x140b77570
namespace f4m_140b77570 {
extern void FUN_140b778d0(void* elem);
extern void FUN_141b10fc0(void* base);
extern void FUN_141b11250(void* alloc);

void FUN_140b77570(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                FUN_140b778d0(data);
                data += 0x158;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    FUN_141b10fc0(reinterpret_cast<uint8_t*>(self) + 0x10);
    FUN_141b11250(self);
}
}   // namespace f4m_140b77570

// @f4 0x140b775e0
namespace f4m_140b775e0 {
extern void FUN_140b77e20(void* elem);
extern void FUN_141b10fc0(void* base);
extern void FUN_141b11250(void* alloc);

void FUN_140b775e0(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                FUN_140b77e20(data);
                data += 0x58;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    FUN_141b10fc0(reinterpret_cast<uint8_t*>(self) + 0x10);
    FUN_141b11250(self);
}
}   // namespace f4m_140b775e0

// @f4 0x140b77650
namespace f4m_140b77650 {
struct BSPlatform_BNetPlatform;  // BSPlatform::BNetPlatform
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>
struct BSPlatform_BNetPlatformArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140b77650();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSPlatform_BNetPlatformArray::FUN_140b77650()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140b77650

// @f4 0x140b77690
namespace f4m_140b77690 {
struct BSPlatform_BSUserContent_DLC;  // BSPlatform::BSUserContent::DLC
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>
struct BSPlatform_BSUserContent_DLCArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140b77690();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSPlatform_BSUserContent_DLCArray::FUN_140b77690()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140b77690

// @f4 0x140b777a0
namespace f4m_140b777a0 {
struct Callable
{
    virtual void Copy();
    virtual void Move();
    virtual void Invoke();
    virtual void TargetType();
    virtual void DeleteThis(bool deallocate);
};

struct FunctionStorage
{
    void* inlineStorage[3];
    Callable* callable;
};

void FUN_140b777a0(FunctionStorage* storage)
{
    Callable* callable = storage->callable;
    if (callable)
    {
        callable->DeleteThis(callable != reinterpret_cast<Callable*>(storage->inlineStorage));
        storage->callable = 0;
    }
}
}   // namespace f4m_140b777a0

// @f4 0x140b777d0
namespace f4m_140b777d0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_140b777d0(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140b777d0

// @f4 0x140b77820
namespace f4m_140b77820 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void FUN_140b77820();
};

void ObjectStub::FUN_140b77820()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_140b77820

// @f4 0x140b77870
namespace f4m_140b77870 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void FUN_140b77870();
};

void ObjectStub::FUN_140b77870()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_140b77870

// @f4 0x140b778d0
namespace f4m_140b778d0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct BSUserContent;
struct Object2_140b778d0;

struct BSUserContent
{
    ~BSUserContent();
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    void* m28; // +0x28
    uint8_t pad30[0x8];
    void* m38; // +0x38
    uint8_t pad40[0x8];
    void* m48; // +0x48
    uint8_t pad50[0x18];
    void* m68; // +0x68
    uint8_t pad70[0x40];
    void* mb0; // +0xb0
    uint8_t padb8[0x10];
    unsigned char mc8; // +0xc8
    uint8_t padc9[0x17];
    void* me0; // +0xe0
    uint8_t pade8[0x8];
    int mf0; // +0xf0
    uint8_t padf4[0x4];
    unsigned char mf8; // +0xf8
    uint8_t padf9[0x17];
    unsigned char m110; // +0x110
    uint8_t pad111[0x17];
    void* m128; // +0x128
    uint8_t pad130[0x8];
    int m138; // +0x138
    uint8_t pad13c[0x4];
    unsigned char m140; // +0x140
};

struct Object2_140b778d0
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_140b5a940(void*);
void* FUN_140b5a9f0(void*);
void* FUN_140b77e20(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*);
void* FUN_141b11250(void*);

// src: PC_PDB_2019 0x140b778d0
BSUserContent::~BSUserContent()
{
    Object2_140b778d0* sub = (Object2_140b778d0*)&this->m140;
    void* value9 = sub->m0;
    if (sub->m0 != 0)
    {
        void* value7 = sub->m0;
        if (sub->m10 != 0)
        {
            void* value2 = sub->m0;
            int value3 = sub->m10;
            void* cur = value2;
            unsigned __int64 cur2 = (unsigned int)value3;
            do
            {
                FUN_140b77e20(cur);
                cur = (uint8_t*)cur + 0x58;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value7 = cur;
        }
        FUN_141b111f0(sub);
        sub->m10 = 0;
        value9 = value7;
    }
    FUN_141b10fc0(&sub->m10);
    FUN_141b11250(sub);
    if (this->m128 != 0)
    {
        FUN_141b111f0(&this->m128);
        this->m138 = 0;
    }
    FUN_141b10fc0(&this->m138);
    FUN_141b11250(&this->m128);
    FUN_140b5a940(&this->m110);
    FUN_140b5a940(&this->mf8);
    if (this->me0 != 0)
    {
        FUN_141b111f0(&this->me0);
        this->mf0 = 0;
    }
    FUN_141b10fc0(&this->mf0);
    FUN_141b11250(&this->me0);
    FUN_140b5a9f0(&this->mc8);
    void* value25 = this->mb0;
    if (this->mb0 != 0)
    {
        void* value23 = this->mb0;
        if (DAT_1438cce00 != 2)
        {
            void* value21 = this->mb0;
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            value23 = value21;
        }
        FUN_141b0f2e0(DAT_1438cc980, value23, 0);
        this->mb0 = 0;
        value25 = value23;
    }
    void* value30 = this->m68;
    if (this->m68 != 0)
    {
        void* value28 = this->m68;
        if (DAT_1438cce00 != 2)
        {
            void* value26 = this->m68;
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            value28 = value26;
        }
        FUN_141b0f2e0(DAT_1438cc980, value28, 0);
        this->m68 = 0;
        value30 = value28;
    }
    void* value35 = this->m48;
    if (this->m48 != 0)
    {
        void* value33 = this->m48;
        if (DAT_1438cce00 != 2)
        {
            void* value31 = this->m48;
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            value33 = value31;
        }
        FUN_141b0f2e0(DAT_1438cc980, value33, 0);
        this->m48 = 0;
        value35 = value33;
    }
    void* value40 = this->m38;
    if (this->m38 != 0)
    {
        void* value38 = this->m38;
        if (DAT_1438cce00 != 2)
        {
            void* value36 = this->m38;
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            value38 = value36;
        }
        FUN_141b0f2e0(DAT_1438cc980, value38, 0);
        this->m38 = 0;
        value40 = value38;
    }
    void* value45 = this->m28;
    if (this->m28 != 0)
    {
        void* value43 = this->m28;
        if (DAT_1438cce00 != 2)
        {
            void* value41 = this->m28;
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            value43 = value41;
        }
        FUN_141b0f2e0(DAT_1438cc980, value43, 0);
        this->m28 = 0;
        value45 = value43;
    }
    void* value50 = this->m18;
    if (this->m18 != 0)
    {
        void* value48 = this->m18;
        if (DAT_1438cce00 != 2)
        {
            void* value46 = this->m18;
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            value48 = value46;
        }
        FUN_141b0f2e0(DAT_1438cc980, value48, 0);
        this->m18 = 0;
        value50 = value48;
    }
    void* value55 = this->m8;
    if (this->m8 != 0)
    {
        void* value53 = this->m8;
        if (DAT_1438cce00 != 2)
        {
            void* value51 = this->m8;
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            value53 = value51;
        }
        FUN_141b0f2e0(DAT_1438cc980, value53, 0);
        this->m8 = 0;
        value55 = value53;
    }
}
}   // namespace f4m_140b778d0

// @f4 0x140b77b80
namespace f4m_140b77b80 {
void FUN_140b77570(void* member);
extern char DAT_142d204c8[];
extern char DAT_142d204a8[];

// src: reasoned name (a destructor body written out: stores its own vtable DAT_142d204c8, destroys the member at offset 0x28
// with FUN_140b77570, then restores the base vtable DAT_142d204a8).
void FUN_140b77b80(void** object)
{
    object[0] = DAT_142d204c8;
    FUN_140b77570(reinterpret_cast<char*>(object) + 0x28);
    object[0] = DAT_142d204a8;
}
}   // namespace f4m_140b77b80

// @f4 0x140b77bd0
namespace f4m_140b77bd0 {
// IMessageBoxCallback's vtable. src: RTTI (??_7IMessageBoxCallback@@6B@ at DAT_142c632f8)
extern const void* DAT_142c632f8;

struct MessageBoxValue;

// Scaleform-style object interface: releases a managed value's payload.
struct MessageBoxObjectInterface
{
	void FUN_1420b9c80(MessageBoxValue* a_value, void* a_data);
};

// Scaleform-style value: object interface, type tag (bit 6 = managed), payload.
struct MessageBoxValue
{
	MessageBoxObjectInterface* m_objectInterface;  // 00
	unsigned int               m_type;             // 08
	unsigned int               m_pad0C;            // 0C
	void*                      m_data;             // 10

	bool IsManaged() const { return (m_type >> 6) & 1; }

	void Clear()
	{
		if (IsManaged())
		{
			m_objectInterface->FUN_1420b9c80(this, m_data);
			m_objectInterface = 0;
		}
		m_type = 0;
	}
};

// A message box callback holding one value at +0x10.
struct MessageBoxValueCallback
{
	const void*     m_vtable;  // 00
	void*           m_unk08;   // 08
	MessageBoxValue m_value;   // 10

	void FUN_140b77bd0();
};

// Destructor body: release the value if it is managed, clear its type, then the base class's vtable.
void MessageBoxValueCallback::FUN_140b77bd0()
{
	m_value.Clear();
	m_vtable = &DAT_142c632f8;
}
}   // namespace f4m_140b77bd0

// @f4 0x140b77c20
namespace f4m_140b77c20 {
// IMessageBoxCallback's vtable. src: RTTI (??_7IMessageBoxCallback@@6B@ at DAT_142c632f8)
extern const void* DAT_142c632f8;

struct MessageBoxValue;

// Scaleform-style object interface: releases a managed value's payload.
struct MessageBoxObjectInterface
{
	void FUN_1420b9c80(MessageBoxValue* a_value, void* a_data);
};

// Scaleform-style value: object interface, type tag (bit 6 = managed), payload.
struct MessageBoxValue
{
	MessageBoxObjectInterface* m_objectInterface;  // 00
	unsigned int               m_type;             // 08
	unsigned int               m_pad0C;            // 0C
	void*                      m_data;             // 10

	bool IsManaged() const { return (m_type >> 6) & 1; }

	void Clear()
	{
		if (IsManaged())
		{
			m_objectInterface->FUN_1420b9c80(this, m_data);
			m_objectInterface = 0;
		}
		m_type = 0;
	}
};

// A message box callback holding one value at +0x10.
struct MessageBoxValueCallback77c20
{
	const void*     m_vtable;  // 00
	void*           m_unk08;   // 08
	MessageBoxValue m_value;   // 10

	void FUN_140b77c20();
};

// Destructor body: release the value if it is managed, clear its type, then the base class's vtable.
void MessageBoxValueCallback77c20::FUN_140b77c20()
{
	m_value.Clear();
	m_vtable = &DAT_142c632f8;
}
}   // namespace f4m_140b77c20

// @f4 0x140b77c70
namespace f4m_140b77c70 {
extern uint8_t DAT_142d204a8[];
extern uint8_t DAT_142d204f8[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(uint64_t, uint64_t);
void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);

void FUN_140b77c70(uint64_t *argument1)

{
  int64_t value1;
  
  *argument1 = (uint64_t)DAT_142d204f8;
  value1 = argument1[4];
  if (value1 != 0) {
    if (DAT_1438cce00 != 2) {
      FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    FUN_141b0f2e0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
    argument1[4] = 0;
    *argument1 = (uint64_t)DAT_142d204a8;
    return;
  }
  *argument1 = (uint64_t)DAT_142d204a8;
  return;
}
}   // namespace f4m_140b77c70

// @f4 0x140b77cf0
namespace f4m_140b77cf0 {
extern uint8_t DAT_142d204a8[];
extern uint8_t DAT_142d204b8[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(uint64_t, uint64_t);
void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);

void FUN_140b77cf0(uint64_t *argument1)

{
  int64_t value1;
  
  *argument1 = (uint64_t)DAT_142d204b8;
  value1 = argument1[4];
  if (value1 != 0) {
    if (DAT_1438cce00 != 2) {
      FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    FUN_141b0f2e0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
    argument1[4] = 0;
    *argument1 = (uint64_t)DAT_142d204a8;
    return;
  }
  *argument1 = (uint64_t)DAT_142d204a8;
  return;
}
}   // namespace f4m_140b77cf0

// @f4 0x140b77d80
namespace f4m_140b77d80 {
uint64_t FUN_140b778d0(uint64_t);

extern unsigned char DAT_142d204e8[];
extern unsigned char DAT_142d204d8[];
extern unsigned char DAT_142d204a8[];

uint64_t FUN_140b77d80(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0x180) - 0x180) = reinterpret_cast<uintptr_t>(DAT_142d204e8);
    FUN_140b778d0((arg1 + 0x180));
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d204d8);
    FUN_140b778d0(arg1 + 0x20);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d204a8);
    return reinterpret_cast<uintptr_t>(DAT_142d204a8);
}
}   // namespace f4m_140b77d80

// @f4 0x140b77dd0
namespace f4m_140b77dd0 {
void FUN_140b778d0(void* member);
extern char DAT_142d204d8[];
extern char DAT_142d204a8[];

// src: reasoned name (a destructor body written out: stores its own vtable DAT_142d204d8, destroys the member at offset 0x20
// with FUN_140b778d0, then restores the base vtable DAT_142d204a8).
void FUN_140b77dd0(void** object)
{
    object[0] = DAT_142d204d8;
    FUN_140b778d0(reinterpret_cast<char*>(object) + 0x20);
    object[0] = DAT_142d204a8;
}
}   // namespace f4m_140b77dd0

// @f4 0x140b77e20
namespace f4m_140b77e20 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140b77e20(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x40));
    if (value1 != 0) {
        int value2 = DAT_1438cce00;
        if (value2 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value1, false);
        *reinterpret_cast<char**>((arg0 + 0x40)) = 0;
    }
    char* value5 = *reinterpret_cast<char**>((arg0 + 0x30));
    if (value5 != 0) {
        int value6 = DAT_1438cce00;
        if (value6 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value5, false);
        *reinterpret_cast<char**>((arg0 + 0x30)) = 0;
    }
    char* value9 = *reinterpret_cast<char**>((arg0 + 0x20));
    if (value9 != 0) {
        int value10 = DAT_1438cce00;
        if (value10 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value9, false);
        *reinterpret_cast<char**>((arg0 + 0x20)) = 0;
    }
    char* value13 = *reinterpret_cast<char**>((arg0 + 0x10));
    if (value13 != 0) {
        int value14 = DAT_1438cce00;
        if (value14 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value13, false);
        *reinterpret_cast<char**>((arg0 + 0x10)) = 0;
    }
    char* value17 = *reinterpret_cast<char**>(arg0);
    if (value17 != 0) {
        int value18 = DAT_1438cce00;
        if (value18 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value17, false);
        *reinterpret_cast<char**>(arg0) = 0;
    }
}
}   // namespace f4m_140b77e20

// @f4 0x140b77f70
namespace f4m_140b77f70 {
// IMessageBoxCallback's vtable. src: RTTI (??_7IMessageBoxCallback@@6B@ at DAT_142c632f8)
extern const void* DAT_142c632f8;

struct MessageBoxValue;

// Scaleform-style object interface: releases a managed value's payload.
struct MessageBoxObjectInterface
{
	void FUN_1420b9c80(MessageBoxValue* a_value, void* a_data);
};

// Scaleform-style value: object interface, type tag (bit 6 = managed), payload.
struct MessageBoxValue
{
	MessageBoxObjectInterface* m_objectInterface;  // 00
	unsigned int               m_type;             // 08
	unsigned int               m_pad0C;            // 0C
	void*                      m_data;             // 10

	bool IsManaged() const { return (m_type >> 6) & 1; }

	void Clear()
	{
		if (IsManaged())
		{
			m_objectInterface->FUN_1420b9c80(this, m_data);
			m_objectInterface = 0;
		}
		m_type = 0;
	}
};

// A message box callback holding one value at +0x10.
struct MessageBoxValueCallback77f70
{
	const void*     m_vtable;  // 00
	void*           m_unk08;   // 08
	MessageBoxValue m_value;   // 10

	void FUN_140b77f70();
};

// Destructor body: release the value if it is managed, clear its type, then the base class's vtable.
void MessageBoxValueCallback77f70::FUN_140b77f70()
{
	m_value.Clear();
	m_vtable = &DAT_142c632f8;
}
}   // namespace f4m_140b77f70

// @f4 0x140b77fc0
namespace f4m_140b77fc0 {
// IMessageBoxCallback's vtable. src: RTTI (??_7IMessageBoxCallback@@6B@ at DAT_142c632f8)
extern const void* DAT_142c632f8;

struct MessageBoxValue;

// Scaleform-style object interface: releases a managed value's payload.
struct MessageBoxObjectInterface
{
	void FUN_1420b9c80(MessageBoxValue* a_value, void* a_data);
};

// Scaleform-style value: object interface, type tag (bit 6 = managed), payload.
struct MessageBoxValue
{
	MessageBoxObjectInterface* m_objectInterface;  // 00
	unsigned int               m_type;             // 08
	unsigned int               m_pad0C;            // 0C
	void*                      m_data;             // 10

	bool IsManaged() const { return (m_type >> 6) & 1; }

	void Clear()
	{
		if (IsManaged())
		{
			m_objectInterface->FUN_1420b9c80(this, m_data);
			m_objectInterface = 0;
		}
		m_type = 0;
	}
};

// A message box callback holding one value at +0x10.
struct MessageBoxValueCallback77fc0
{
	const void*     m_vtable;  // 00
	void*           m_unk08;   // 08
	MessageBoxValue m_value;   // 10

	void FUN_140b77fc0();
};

// Destructor body: release the value if it is managed, clear its type, then the base class's vtable.
void MessageBoxValueCallback77fc0::FUN_140b77fc0()
{
	m_value.Clear();
	m_vtable = &DAT_142c632f8;
}
}   // namespace f4m_140b77fc0
