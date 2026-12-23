// src/f4staging/f4blk_140d00000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x140d07000
namespace f4m_140d07000 {
// An output stream over a fixed buffer.  src: reasoned name
struct ByteStream {
    uint8_t m_pad00[8];         // 0x00
    uint8_t* m_pBase;           // 0x08
    uint8_t m_pad10[0x14];      // 0x10
    uint32_t m_uOffset;         // 0x24
};

// Copies the buffer contents to the destination and advances the cursor.
// src: reasoned name
void FUN_140d07000(ByteStream* self, void* destination, uint32_t size)
{
    memcpy(destination, self->m_pBase + self->m_uOffset, size);
    self->m_uOffset += size;
}
}   // namespace f4m_140d07000

// @f4 0x140d07050
namespace f4m_140d07050 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d38b38[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b14580(void*, void*);

void* FUN_140d07050(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d38b38;
    FUN_141b14580(apArg1->m10, (&apArg1->m8)[0]);
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d07050

// @f4 0x140d070f0
namespace f4m_140d070f0 {
namespace BSUtilities
{
float FUN_141c94520(unsigned short half); // ConvertHalfToFloat
}

class ScrapHeap;

class BGSSaveLoadScrapBuffer
{
public:
    unsigned char* pBuffer;
    ScrapHeap* pScrapHeap;
    unsigned int uiAllocationSize;
};

class NiQuaternion
{
public:
    float w, x, y, z;
};

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();
    void LoadDataHalf(NiQuaternion* apData, unsigned int auiSize);

private:
    void LoadData(void* apData, unsigned int auiSize)
    {
        memcpy(apData, Buffer.pBuffer + iBufferPosition, auiSize);
        iBufferPosition += auiSize;
    }

    BGSSaveLoadScrapBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PC_PDB_2019 0x140d070f0
void BGSLoadGameBuffer::LoadDataHalf(NiQuaternion* apData, unsigned int auiSize)
{
    const unsigned int count = auiSize / sizeof(float);
    float* components = reinterpret_cast<float*>(apData);
    for (unsigned int index = 0; index < count; ++index) {
        unsigned short half;
        LoadData(&half, sizeof(half));
        *components++ = BSUtilities::FUN_141c94520(half);
    }
}
}   // namespace f4m_140d070f0

// @f4 0x140d071c0
namespace f4m_140d071c0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d071c0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d071c0

// @f4 0x140d07210
namespace f4m_140d07210 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140d07210 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140d07210 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140d07210* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140d07210* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140d07210(void* context, Entry140d07210** item)
{
    EntryManager140d07210* manager = DAT_1458cd0a0;
    Entry140d07210* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140d07210

// @f4 0x140d07260
namespace f4m_140d07260 {
extern "C" {
void FUN_140d07960(void* self);
}

// FUN_140d07260: clear the head pointer and initialize the object.
void* FUN_140d07260(void* self)
{
    *(void**)self = nullptr;
    FUN_140d07960(self);
    return self;
}
}   // namespace f4m_140d07260

// @f4 0x140d07290
namespace f4m_140d07290 {
extern "C" void FUN_140d069a0(void* self);
extern "C" void FUN_140d06340(void* self);
extern "C" void FUN_140d077f0(void* self, void* buf, void* arg);
extern "C" void FUN_140430040(void* self, void* buf);
extern "C" void FUN_140cd9da0(const char* fmt, const char* name, uint32_t id);
extern "C" void FUN_140d069d0(void* self);
extern "C" uint8_t DAT_142c56c68[];
extern "C" const char DAT_142d38c70[];

struct BGSLoadFormBuffer_140d07290 {
    void* vtable;
    uint8_t unk08[0x48];
};

struct Arg_140d07290 {
    uint8_t unk00[0x14];
    uint32_t unk14;
};

extern "C" void FUN_140d07290(void* self, Arg_140d07290* arg)
{
    BGSLoadFormBuffer_140d07290 buf;
    FUN_140d069a0(&buf);
    FUN_140d06340(reinterpret_cast<uint8_t*>(&buf) + 0x28);
    buf.vtable = DAT_142c56c68;
    FUN_140d077f0(self, &buf, arg);
    void** vtbl = *reinterpret_cast<void***>(arg);
    void* r = reinterpret_cast<void*(*)(void*)>(vtbl[0x33])(arg);
    if (r != nullptr) {
        FUN_140430040(r, &buf);
    } else {
        void** vtbl2 = *reinterpret_cast<void***>(arg);
        uint32_t id = arg->unk14;
        const char* name = reinterpret_cast<const char*(*)(void*)>(vtbl2[0x3a])(arg);
        FUN_140cd9da0(DAT_142d38c70, name, id);
    }
    FUN_140d069d0(&buf);
}
}   // namespace f4m_140d07290

// @f4 0x140d07420
namespace f4m_140d07420 {
extern uint8_t DAT_142c56c68;
extern const char DAT_142d38c70;

struct FlagObject_140d07420
{
    uint8_t unk00[0x20];                 
    uint8_t flag;                        
};

struct ExtraList_140d07420;

struct RefObject_140d07420
{
    uint8_t unk00[0xf0];                 
    FlagObject_140d07420* flags;         
    uint8_t unkf8[8];                    
    ExtraList_140d07420* extraData;
};

struct FormObject_140d07420;

struct FormVTable_140d07420
{
    void* unk00[51];                                             
    RefObject_140d07420* (*unk198)(FormObject_140d07420* form);
    void* unk1a0[6];
    const char* (*unk1d0)(FormObject_140d07420* form);
};

struct FormObject_140d07420
{
    FormVTable_140d07420* vptr;  
    uint8_t unk08[0xc];          
    uint32_t formId;             
};

struct SubBuffer_140d07420
{
    uint64_t unk00;
};

struct FormData_140d07420
{
    uint8_t unk00[0x28];
};

struct Object_140d07420
{
    void* vptr;
    uint8_t unk08[0x20];
    FormData_140d07420 data;
};

extern "C" {
void FUN_140d069a0(void* obj);
void FUN_140d06340(void* obj);
void FUN_140d069d0(void* obj);
void FUN_140d077f0(SubBuffer_140d07420* self, Object_140d07420* lfb, FormObject_140d07420* apForm);
void FUN_1403f0cd0(RefObject_140d07420* ref, Object_140d07420* lfb);
void FUN_140095c90(ExtraList_140d07420* extraData, const SubBuffer_140d07420* buffer);
void FUN_140cd9da0(const char* format, ...);
}

static inline bool FlagsEnabled_140d07420(FlagObject_140d07420* flags)
{
    if (!flags)
        return false;
    uint8_t mask = flags->flag & 1;
    return mask != 0;
}

// src: PC_PDB_2019 0x140d07420
void FUN_140d07420(SubBuffer_140d07420* self, FormObject_140d07420* apForm)
{
    Object_140d07420 lfb;
    FUN_140d069a0(&lfb);
    FUN_140d06340(&lfb.data);
    lfb.vptr = &DAT_142c56c68;

    FUN_140d077f0(self, &lfb, apForm);

    RefObject_140d07420* ref = apForm->vptr->unk198(apForm);
    if (ref)
    {
        if (FlagsEnabled_140d07420(ref->flags))
            FUN_1403f0cd0(ref, &lfb);
        else
            FUN_140095c90(ref->extraData, self);
    }
    else
    {
        uint32_t formId = apForm->formId;
        const char* name = apForm->vptr->unk1d0(apForm);
        FUN_140cd9da0(&DAT_142d38c70, name, formId);
    }

    FUN_140d069d0(&lfb);
}
}   // namespace f4m_140d07420

// @f4 0x140d074f0
namespace f4m_140d074f0 {
// src: RTTI (vtable ??_7BGSSaveGameBuffer@@6B@)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    char state[0x20];
    void* form;
};

struct Target_140d074f0 { };

struct Form_140d074f0
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual Target_140d074f0* GetTarget();
    virtual void w52();
    virtual void w53();
    virtual void w54();
    virtual void w55();
    virtual void w56();
    virtual void w57();
    virtual const char* GetName();
    char pad[0x14 - 8];
    uint32_t formID;
    char pad18[2];
    uint8_t flag;
};

struct Saver_140d074f0
{
    void FUN_140d074f0(Form_140d074f0* form);
};

void FUN_140d09300(void* buffer);
void FUN_140d09510(void* buffer, uint32_t id, uint32_t mask, uint32_t flag, bool extra);
void FUN_14042fde0(void* target, void* buffer);
void FUN_140d07960(void* self, void* buffer);
bool FUN_140ceea60(void* mgr);
void FUN_140cd9da0(void* log, const char* name, uint32_t id);
extern void* DAT_145a735c8;
extern char DAT_142d38d90;

void Saver_140d074f0::FUN_140d074f0(Form_140d074f0* form)
{
    Target_140d074f0* target = form->GetTarget();
    if (target)
    {
        char storage[0x30];
        BGSSaveGameBuffer* buffer = (BGSSaveGameBuffer*)storage;
        FUN_140d09300(buffer);
        uint8_t flag = form->flag;
        uint32_t id = form->formID;
        bool extra = FUN_140ceea60(DAT_145a735c8);
        FUN_140d09510(buffer, id, 0x10000000, flag, extra);
        buffer->form = form;
        FUN_14042fde0(target, buffer);
        FUN_140d07960(this, buffer);
        buffer->BGSSaveGameBuffer::~BGSSaveGameBuffer();
    }
    else
    {
        uint32_t id = form->formID;
        FUN_140cd9da0(&DAT_142d38d90, form->GetName(), id);
    }
}
}   // namespace f4m_140d074f0

// @f4 0x140d075d0
namespace f4m_140d075d0 {
typedef __int64 (*Callback)(__int64);
extern unsigned char DAT_142d38df0[];
extern unsigned char DAT_145a735c8[];
void FUN_1403f05d0(__int64, __int64);
void FUN_140cd9da0(__int64, __int64, int);
unsigned char FUN_140ceea60(__int64);
void FUN_140d07960(__int64, __int64);
void FUN_140d09300(__int64);
void FUN_140d09510(__int64, int, int, int, unsigned char);
void FUN_140d098d0(__int64);

void FUN_140d075d0(__int64 value, __int64 obj)
{
    struct Locals {
        __int64 first;
        __int64 second;
        __int64 third;
        __int64 fourth;
        __int64 fifth;
        __int64 sixth;
    } locals;
    __int64 value3;
    unsigned int value4;
    unsigned int value5;
    __int64 value6;
    __int64 ptr;
    unsigned int value7;
    __int64 value2 = ((Callback)*(__int64*)((char*)*(__int64*)obj + 0x198))(obj);
    if (value2 != 0) {
        FUN_140d09300((__int64)&locals);
        value3 = *(__int64*)DAT_145a735c8;
        value4 = *(unsigned char*)((char*)obj + 0x1a);
        value5 = *(int*)((char*)obj + 0x14);
        FUN_140d09510((__int64)&locals, value5, 4, value4, FUN_140ceea60(value3));
        value6 = (__int64)&locals;
        locals.sixth = obj;
        FUN_1403f05d0(value2, value6);
        FUN_140d07960(value, (__int64)&locals);
        FUN_140d098d0((__int64)&locals);
    } else {
        ptr = *(__int64*)obj;
        value7 = *(int*)((char*)obj + 0x14);
        FUN_140cd9da0((__int64)DAT_142d38df0, ((Callback)*(__int64*)((char*)ptr + 0x1d0))(obj), value7);
    }
}
}   // namespace f4m_140d075d0

// @f4 0x140d076b0
namespace f4m_140d076b0 {
struct ByteBufferWriter_140d076b0 {
    void* vtable;
    char* data;
    uint32_t size;
    uint32_t position;
};

uint32_t FUN_140cda040(const char* data, uint32_t* outLength);
void FUN_140d0a110(ByteBufferWriter_140d076b0* buffer, uint32_t newSize);
void FUN_140d09c70(ByteBufferWriter_140d076b0* buffer, uint32_t length);
void FUN_140d0a090(ByteBufferWriter_140d076b0* buffer, const char* data, uint32_t length, uint32_t position, uint8_t flag);

void FUN_140d076b0(ByteBufferWriter_140d076b0** source, ByteBufferWriter_140d076b0* buffer)
{
    const char* data = (const char*)*source;
    uint32_t length = 0;
    const char* payload = data + 1;
    uint32_t consumed = FUN_140cda040(payload, &length);
    uint8_t tag = (uint8_t)data[0];
    payload += consumed;

    uint32_t newPosition = buffer->position + 1;
    if (newPosition > buffer->size)
        FUN_140d0a110(buffer, newPosition);
    buffer->data[buffer->position] = tag;
    buffer->position = newPosition;

    FUN_140d09c70(buffer, length);

    uint32_t position = buffer->position;
    uint32_t len = length;
    FUN_140d0a090(buffer, payload, len, position, 1);
}
}   // namespace f4m_140d076b0

// @f4 0x140d07750
namespace f4m_140d07750 {
extern "C" void FUN_140d06e20(void* self, void* out, uint32_t a, uint32_t b);
extern "C" uint32_t FUN_140d06dc0(void* self);
extern "C" int FUN_140cd9fc0(uint32_t value);
extern "C" void FUN_1406575d0(void* self, uint32_t count);
extern "C" void FUN_140cd9ff0(void* dst, uint32_t value);
extern "C" void* FUN_142936d44(void* dst, const void* src, size_t count);

struct Cls_140d07750 {
    uint8_t unk00[8];
    uint8_t* data;
    uint8_t unk10[0x14];
    uint32_t unk24;
};

extern "C" void FUN_140d07750(void** out, Cls_140d07750* self)
{
    uint8_t tag;
    FUN_140d06e20(self, &tag, 1, 1);
    uint32_t len = FUN_140d06dc0(self);
    if (len != 0) {
        uint32_t sz = static_cast<uint32_t>(FUN_140cd9fc0(len));
        FUN_1406575d0(out, len + 1 + sz);
        uint8_t* dst = static_cast<uint8_t*>(*out);
        *dst = tag;
        ++dst;
        FUN_140cd9ff0(dst, len);
        FUN_142936d44(dst + sz, self->data + self->unk24, len);
        self->unk24 += len;
    }
}
}   // namespace f4m_140d07750

// @f4 0x140d07960
namespace f4m_140d07960 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

int GetPackedUIntSize(unsigned int value);

struct Buffer_FUN_140d07960 {
    uint8_t* data;
};

struct Blob_FUN_140d07960 {
    void* unk00;
    void* bytes;
    uint32_t unk10;
    uint32_t size;
    void* unk18;
    uint8_t type;
};

struct ContextSave {
    explicit ContextSave(uint32_t value) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

void FUN_1406575d0(Buffer_FUN_140d07960* buffer, uint32_t size);
void FUN_140cd9ff0(uint8_t* dest, uint32_t value);

void FUN_140d07960(Buffer_FUN_140d07960* buffer, Blob_FUN_140d07960* blob) {
    ContextSave context(0x58);
    uint32_t size = blob->size;
    if (size) {
        uint32_t packed = GetPackedUIntSize(size);
        FUN_1406575d0(buffer, size + 1 + packed);
        uint8_t* p = buffer->data;
        *p = blob->type;
        ++p;
        FUN_140cd9ff0(p, size);
        memcpy(p + packed, blob->bytes, size);
    }
    context.Restore();
}
}   // namespace f4m_140d07960

// @f4 0x140d07a10
namespace f4m_140d07a10 {
// src: PC_PDB_2019 0x140d07a10 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

extern char DAT_14378a198[];

struct BSTHashMap_TESForm_BGSLoadGameSubBuffer_BSTDefau_85e4
{
    uint8_t pad00[0xc];
    uint32_t unk0C;   // 0C
    uint32_t unk10;   // 10
    uint32_t unk14;   // 14
    void* unk18;   // 18
    uint8_t pad20[0x8];
    uint64_t unk28;   // 28
    uint8_t pad30[0xc];
    uint32_t unk3C;   // 3C
    uint32_t unk40;   // 40
    uint32_t unk44;   // 44
    void* unk48;   // 48
    uint8_t pad50[0x8];
    uint64_t unk58;   // 58
    uint8_t pad60[0xc];
    uint32_t unk6C;   // 6C
    uint32_t unk70;   // 70
    uint32_t unk74;   // 74
    void* unk78;   // 78
    uint8_t pad80[0x8];
    uint64_t unk88;   // 88
};

class BGSSaveLoadQueuedSubBufferMap
{
public:
    BGSSaveLoadQueuedSubBufferMap();

    BSTHashMap_TESForm_BGSLoadGameSubBuffer_BSTDefau_85e4 QueuedSubBuffers;   // 00 BSTHashMap<TESForm *,BGSLoadGameSubBuffer,BSTDefaultScatterTable>[144B]
};

BGSSaveLoadQueuedSubBufferMap::BGSSaveLoadQueuedSubBufferMap()
{
    QueuedSubBuffers.unk0C = 0;
    QueuedSubBuffers.unk10 = 0;
    QueuedSubBuffers.unk14 = 0;
    QueuedSubBuffers.unk18 = (void*)DAT_14378a198;
    QueuedSubBuffers.unk28 = 0;
    QueuedSubBuffers.unk3C = 0;
    QueuedSubBuffers.unk40 = 0;
    (&QueuedSubBuffers.unk44)[0] = 0;
    QueuedSubBuffers.unk48 = (void*)DAT_14378a198;
    QueuedSubBuffers.unk58 = 0;
    QueuedSubBuffers.unk6C = 0;
    QueuedSubBuffers.unk70 = 0;
    QueuedSubBuffers.unk74 = 0;
    (&QueuedSubBuffers.unk78)[0] = (void*)DAT_14378a198;
    QueuedSubBuffers.unk88 = 0;
}
}   // namespace f4m_140d07a10

// @f4 0x140d07a60
namespace f4m_140d07a60 {
class MemoryManager;
void FUN_140d07a60(uint8_t *self);
class MemoryManager {
    friend void FUN_140d07a60(uint8_t *self);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_140d08970(uint8_t *);

void FUN_140d07a60(uint8_t *self)
{
    struct { uint8_t *v; } w_v1;
    uint8_t *v2;
    int64_t v3;
    int v4;
    int64_t *v5;

    v2 = self + 0x14;
    v3 = 3;
    do {
        if (*(int64_t *)(v2 + 0x14) != 0) {
            v4 = *(int *)(v2 + -8);
            if (v4 != 0) {
                v5 = (int64_t *)(*(int64_t *)(v2 + 0x14) + 0x10);
                do {
                    v4 = v4 + -1;
                    if (*v5 != 0) {
                        w_v1.v = (uint8_t *)v5[-1];
                        if (DAT_1438cce00 != 2) {
                            MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
                        }
                        ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(w_v1.v), false);
                        *v5 = 0;
                    }
                    v5 = v5 + 3;
                } while (v4 != 0);
            }
        }
        else {
            *(uint32_t *)(v2 + -8) = 0;
        }
        *(uint32_t *)(v2 + -4) = *(uint32_t *)(v2 + -8);
        *(uint32_t *)v2 = *(uint32_t *)(v2 + -8);
        v3 = v3 + -1;
        v2 = v2 + 0x30;
    } while (v3 != 0);
    v4 = 2;
    v2 = self + 0x98;
    do {
        v2 = v2 + -0x30;
        FUN_140d08970 ((uint8_t *)v2);
        v4 = v4 + -1;
    } while (v4 >= 0);
    return;
}
}   // namespace f4m_140d07a60

// @f4 0x140d07cf0
namespace f4m_140d07cf0 {
void FUN_140d07e50(void*, int);

void FUN_140d07cf0(void* apArg1)
{
    FUN_140d07e50(apArg1, 0);
    FUN_140d07e50(apArg1, 1);
    FUN_140d07e50(apArg1, 2);
}
}   // namespace f4m_140d07cf0

// @f4 0x140d07d30
namespace f4m_140d07d30 {
class TESForm;

namespace BSCRC32 {
void GenerateCRC(unsigned int&, unsigned long long, unsigned int);

inline unsigned int HashForm(TESForm* form) {
    unsigned int hash;
    GenerateCRC(hash, reinterpret_cast<unsigned long long>(form), 0);
    return hash;
}
}

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void Deallocate(void*, bool);

protected:
    static void UpdateInitState(char*, unsigned int*);
};

class BGSLoadGameSubBuffer {
public:
    char* buffer;
};

struct QueuedSubBufferEntry {
    TESForm* form;
    BGSLoadGameSubBuffer subBuffer;
    QueuedSubBufferEntry* next;
};

struct QueuedSubBufferTable {
    void Remove(QueuedSubBufferEntry* entry, QueuedSubBufferEntry* previous, BGSLoadGameSubBuffer& buffer) {
        QueuedSubBufferEntry* next = entry->next;
        buffer = entry->subBuffer;
        if (next == end) {
            if (previous)
                previous->next = end;
            entry->next = nullptr;
        } else {
            entry->next = nullptr;
            memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
            next->next = nullptr;
        }
        ++freeCount;
    }

    unsigned long long reservedBase;
    unsigned int reserved;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    QueuedSubBufferEntry* end;
    unsigned long long reservedAllocator;
    QueuedSubBufferEntry* entries;
};

class BGSSaveLoadQueuedSubBufferMap {
public:
    void ClearQueuedSubBuffer(TESForm* apForm);

private:
    QueuedSubBufferTable queuedSubBuffers[3];
};

// src: PC_PDB_2019 0x140d07d30
void BGSSaveLoadQueuedSubBufferMap::ClearQueuedSubBuffer(TESForm* apForm) {
    for (size_t index = 0; index < sizeof(queuedSubBuffers) / sizeof(queuedSubBuffers[0]); ++index) {
        QueuedSubBufferTable& table = queuedSubBuffers[index];
        const unsigned int hash = BSCRC32::HashForm(apForm);
        QueuedSubBufferEntry* entries = table.entries;
        if (!entries)
            continue;

        QueuedSubBufferEntry* entry = entries + ((table.capacity - 1) & hash);
        if (!entry->next)
            continue;

        QueuedSubBufferEntry* previous = nullptr;
        do {
            if (entry->form == apForm) {
                BGSLoadGameSubBuffer buffer;
                table.Remove(entry, previous, buffer);
                MemoryManager::GetSingleton().Deallocate(buffer.buffer, false);
                break;
            }
            previous = entry;
            entry = entry->next;
        } while (entry != table.end);
    }
}
}   // namespace f4m_140d07d30

// @f4 0x140d07e50
namespace f4m_140d07e50 {
struct PendingEntry {
    void* first;
    void* second;
    void* pending;
};

struct PendingBucket {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t count;
    uint32_t flushed;
    uint32_t total;
    uint64_t unk18;
    uint64_t unk20;
    PendingEntry* entries;
};

struct PendingTable {
    PendingBucket buckets[1];
};

void FUN_140d08ac0(int32_t* bucket, void* first, void* second);

// Flushes every pending entry in the bucket and resets its counters to the entry count.
void FUN_140d07e50(PendingTable* table, int32_t bucket) {
    int32_t key = bucket;
    PendingBucket* slot = &table->buckets[bucket];
    PendingEntry* entry = slot->entries;
    if (entry) {
        for (uint32_t remaining = slot->count; remaining != 0;) {
            --remaining;
            if (entry->pending) {
                FUN_140d08ac0(&key, entry->first, entry->second);
                entry->pending = 0;
            }
            ++entry;
        }
    } else {
        slot->count = 0;
    }
    slot->flushed = slot->count;
    slot->total = slot->count;
}
}   // namespace f4m_140d07e50

// @f4 0x140d07ef0
namespace f4m_140d07ef0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140d07ef0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140d07ef0

// @f4 0x140d07f20
namespace f4m_140d07f20 {
void FUN_1400115b0(void *object);

int FUN_140d07f20(void *object) {
  FUN_1400115b0(*reinterpret_cast<void **>(object));
  return 1;
}
}   // namespace f4m_140d07f20

// @f4 0x140d07f50
namespace f4m_140d07f50 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d07f50(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d07f50

// @f4 0x140d07fd0
namespace f4m_140d07fd0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d07fd0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d07fd0
