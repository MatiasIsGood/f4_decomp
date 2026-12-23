// src/f4staging/f4blk_142130000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1421310d0
namespace f4m_1421310d0 {
// Empty stub: returns immediately without touching any state.
void FUN_1421310d0() {
}
}   // namespace f4m_1421310d0

// @f4 0x1421310e0
namespace f4m_1421310e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    uint8_t pad0[0x18];
    Object3* m18;
    unsigned char m20;
    uint8_t pad21[0x17];
    Object2* m38;
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10;
    uint8_t pad11[0x7];
    void* m18;
    uint8_t pad20[0xb0];
    unsigned char md0;
};

struct Object3
{
    uint8_t pad0[0x48];
    Object4* m48;
};

struct Object4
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
    virtual Object8* vf9(void*);
};

struct Object5
{
    Object6* m0;
    void* m8;
};

struct Object6
{
    uint8_t pad0[0x18];
    unsigned char m18;
};

struct Object7
{
    void* m0;
};

struct Object8
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void* vf8(void*);
    unsigned short m8;
    uint8_t pada[0x6];
    unsigned short m10;
};

extern unsigned char DAT_142eba580[];
extern const char DAT_142ebab60[];
extern const char DAT_142ebaba8[];

void FUN_1421355b0(void*, Object8*);
void FUN_142136380(void*, const char*);
void FUN_1421363f0(void*, const char*, int, int);
void* FUN_1421fc420(void*, int);

void FUN_1421310e0(Object* apArg1)
{
    Object8* value9;
    if ((apArg1->m38->md0 & 8) == 0)
    {
        if (apArg1->m18->m48 == 0)
        {
            FUN_142136380(&apArg1->m20, DAT_142ebab60);
            return;
        }
        Object8* result = (Object8*)apArg1->m18->m48->vf9(apArg1);
        value9 = result;
    }
    else
    {
        Object7* value7;
        Object2* sub2 = apArg1->m38;
        void* value3 = sub2->m18;
        Object5* sub = (Object5*)&sub2->m10;
        if ((unsigned __int64)value3 >= 0x18)
        {
            void* value4 = sub->m0;
            (&sub->m0)[0] = (Object6*)((uint8_t*)value4 + 0x18);
            (&sub->m8)[0] = (uint8_t*)((uint8_t*)value3 - 0x18);
            value7 = (Object7*)value4;
        }
        else
        {
            void* result2 = FUN_1421fc420(sub, 0x18);
            value7 = (Object7*)result2;
        }
        if (value7 == 0)
        {
            return;
        }
        (&value7->m0)[0] = DAT_142eba580;
        value9 = (Object8*)value7;
    }
    if (value9 != 0)
    {
        value9->vf8(apArg1);
        FUN_1421363f0(&apArg1->m20, DAT_142ebaba8, value9->m10, value9->m8);
        FUN_1421355b0(apArg1, value9);
    }
}
}   // namespace f4m_1421310e0

// @f4 0x142131280
namespace f4m_142131280 {
struct Object_142131280
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

struct Flags_142131280
{
    uint8_t unk00[0xd0];
    uint8_t flags;   
};

struct Inner_142131280
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
    void* unk48;
};

struct Handler_142131280
{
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
    virtual void unk58(void* self, void* arg);
};

extern char DAT_142ebb020;
extern char DAT_142ebb070;

void FUN_142136380(void* self, const char* message);

void FUN_142131280(Object_142131280* self, void* arg)
{
    Flags_142131280* flags = (Flags_142131280*)self->unk38;
    if (!(flags->flags & 8))
    {
        Inner_142131280* inner = (Inner_142131280*)self->unk18;
        Handler_142131280* handler = (Handler_142131280*)inner->unk48;
        if (handler == 0)
        {
            FUN_142136380((uint8_t*)self + 0x20, &DAT_142ebb020);
            return;
        }
        handler->unk58(self, arg);
        return;
    }

    FUN_142136380((uint8_t*)self + 0x20, &DAT_142ebb070);
}
}   // namespace f4m_142131280

// @f4 0x1421312d0
namespace f4m_1421312d0 {
extern const char DAT_142ebabd8[];

namespace Scaleform {
namespace GFx {

struct TagInfo {
    uint32_t TagType;
    uint32_t TagOffset;
    uint32_t TagLength;
    uint32_t TagDataOffset;
};

struct Stream {
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint8_t field28;
    uint8_t UnusedBits;
    uint16_t field2a;
    uint32_t field2c;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint32_t field48;
    uint32_t Pos;
    uint32_t DataSize;
    uint32_t field54;
    uint64_t field58;
    uint8_t* pBuffer;
};

struct MemoryHeap {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void* Alloc(size_t size, void* info) = 0;
};

struct LoadTaskData {
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    MemoryHeap* pHeap;
};

struct ButtonDef;

class LoadProcess {
public:
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t LogBase;
    uint64_t field28;
    uint64_t field30;
    LoadTaskData* pLoadData;
    uint64_t field40;
    uint64_t field48;
    Stream ProcessStream;
    uint64_t fieldB8[0x60];
    uint32_t LoadState;
    uint32_t field3bc;
    uint64_t field3c0[11];
    Stream* pAltStream;
};

}
}

bool FUN_1422fa590(Scaleform::GFx::Stream* stream, int32_t size);
void FUN_1421363f0(const void* logBase, const char* fmt, ...);
Scaleform::GFx::ButtonDef* FUN_14231e250(void* mem);
void FUN_14231eba0(Scaleform::GFx::ButtonDef* def, Scaleform::GFx::LoadProcess* p, uint32_t tagType);
void FUN_1421f6470(Scaleform::GFx::LoadTaskData* loadData, uint32_t* rid, Scaleform::GFx::ButtonDef* def);
void FUN_142128e20(Scaleform::GFx::ButtonDef* def);

namespace Scaleform {
namespace GFx {

// src: PC_PDB_2019 0x1421312d0
void GFx_ButtonCharacterLoader(LoadProcess* p, TagInfo const& tagInfo)
{
    Stream* stream = p->pAltStream;
    if (!stream) {
        stream = &p->ProcessStream;
    }

    uint32_t dataSize = stream->DataSize;
    stream->UnusedBits = 0;
    if (static_cast<int32_t>(dataSize - stream->Pos) < 2) {
        FUN_1422fa590(stream, 2);
    }

    uint16_t chId = static_cast<uint16_t>(
        (static_cast<uint16_t>(stream->pBuffer[stream->Pos + 1]) << 8) |
        static_cast<uint16_t>(stream->pBuffer[stream->Pos]));
    stream->Pos += 2;

    FUN_1421363f0(&p->LogBase, DAT_142ebabd8, chId);

    void* mem = p->pLoadData->pHeap->Alloc(0x60, 0);
    ButtonDef* ch = mem ? FUN_14231e250(mem) : 0;

    FUN_14231eba0(ch, p, tagInfo.TagType);

    if (p->LoadState == 0) {
        uint32_t rid = chId;
        FUN_1421f6470(p->pLoadData, &rid, ch);
    }

    if (ch) {
        FUN_142128e20(ch);
    }
}

}
}
}   // namespace f4m_1421312d0

// @f4 0x1421313d0
namespace f4m_1421313d0 {
struct Object_142138f80;

struct RefObject_1421313d0
{
    uint64_t unk00;          
    long refCount;           
    uint32_t unk0c;          
};

struct Handle_1421313d0
{
    RefObject_1421313d0* object;    
    void* unk08;                    
};

static inline RefObject_1421313d0* untag_1421313d0(RefObject_1421313d0* value)
{
    return (RefObject_1421313d0*)((uintptr_t)value & ~(uintptr_t)3);
}

struct Destroyer_1421313d0
{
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
    virtual void unk60(void* object);
};

struct NestedVTable_1421313d0
{
    virtual void unk00();
    virtual void dispatch(Handle_1421313d0* handle, void* extra);
    uint8_t unk08[0x30];     
    void* unk38;             
};

struct ExtraHolder_1421313d0
{
    uint8_t unk00[0x18];     
    void* unk18;             
};

struct OutParam_1421313d0
{
    uint8_t unk00[0x18];     
};

struct VTableObj88_1421313d0
{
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
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void dispatch(Handle_1421313d0* handle, void* extra);
};

struct MainObject_1421313d0
{
    uint8_t unk00[0x18];              
    ExtraHolder_1421313d0* unk18;     
    OutParam_1421313d0 unk20;         
    NestedVTable_1421313d0* unk38;    
    uint8_t unk40[0x10];              
    uint8_t unk50[0x368];             
    uint32_t unk3b8;                  
    uint8_t unk3bc[4];                
    VTableObj88_1421313d0* unk3c0;    
    uint8_t unk3c8[0x50];             
    void* unk418;                     
};

extern uint8_t DAT_142eba770;
extern Object_142138f80* DAT_146577eb0;

void FUN_142123160(Handle_1421313d0* out, void* source);
void FUN_1422fb790(void* target, Handle_1421313d0* handle);
void FUN_1421363f0(void* out, void* name, void* value);

void FUN_1421313d0(MainObject_1421313d0* self)
{
    Handle_1421313d0 handle;
    FUN_142123160(&handle, self->unk38->unk38);

    void* target = self->unk418;
    if (!target)
        target = &self->unk50;
    FUN_1422fb790(target, &handle);

    ExtraHolder_1421313d0* holder = self->unk18;
    void* extra = holder->unk18;
    if (self->unk3b8 == 1)
        self->unk3c0->dispatch(&handle, extra);
    else
        self->unk38->dispatch(&handle, extra);

    RefObject_1421313d0* memberOwner = untag_1421313d0(handle.object);
    FUN_1421363f0(&self->unk20, &DAT_142eba770, &memberOwner->unk0c);

    RefObject_1421313d0* dying = untag_1421313d0(handle.object);
    if (_InterlockedDecrement(&dying->refCount) == 0)
        (*reinterpret_cast<Destroyer_1421313d0**>(&DAT_146577eb0))->unk60(dying);
}
}   // namespace f4m_1421313d0

// @f4 0x142131960
namespace f4m_142131960 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object_142131960;
struct Object2_142131960;
struct Object3_142131960;
struct Object4_142131960;

struct Object_142131960
{
    uint8_t pad0[0x18];
    Object3_142131960* m18; // +0x18
    unsigned char m20; // +0x20
    uint8_t pad21[0x17];
    Object2_142131960* m38; // +0x38
};

struct Object2_142131960
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

struct Object3_142131960
{
    uint8_t pad0[0x48];
    Object4_142131960* m48; // +0x48
};

struct Object4_142131960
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
    virtual void vf12(Object_142131960*, void*);
};

void FUN_142136380(void*, const char*, void*);

// Scaleform::GFx::GFx_DoInitActionLoader in the 2019 PC symbols; placeholder name kept (free function: 2 PDB params vs 3 in source)
void FUN_142131960(Object_142131960* apArg1, void* apArg2, void* apArg3)
{
    if ((apArg1->m38->md0 & 8) == 0)
    {
        if (apArg1->m18->m48 == 0)
        {
            FUN_142136380(&apArg1->m20, "GFx_DoInitActionLoader - AS2 support is not installed. Tag is skipped.", apArg3);
            return;
        }
        apArg1->m18->m48->vf12(apArg1, apArg2);
        return;
    }
    FUN_142136380(&apArg1->m20, "GFx_DoInitActionLoader - DoInitAction tag shouldn't appear in AS3 swf. Tag is skipped.", apArg3);
}
}   // namespace f4m_142131960

// @f4 0x1421319b0
namespace f4m_1421319b0 {
extern void FUN_1421363f0(uint64_t, uint64_t);
extern void FUN_1422fa590(uint64_t, uint64_t);

void FUN_1421319b0(int64_t argument1)
{
  int64_t value1;

  value1 = *(int64_t *)(argument1 + 0x418);
  if (value1 == 0) {
    value1 = argument1 + 0x50;
  }
  *(uint8_t *)(value1 + 0x29) = 0;
  if (*(int *)(value1 + 0x50) - *(int *)(value1 + 0x4c) < 2) {
    FUN_1422fa590((uint64_t)(value1), (uint64_t)(2));
  }
  *(int *)(value1 + 0x4c) = *(int *)(value1 + 0x4c) + 2;
  value1 = *(int64_t *)(argument1 + 0x418);
  if (value1 == 0) {
    value1 = argument1 + 0x50;
  }
  *(uint8_t *)(value1 + 0x29) = 0;
  if (*(int *)(value1 + 0x50) - *(int *)(value1 + 0x4c) < 2) {
    FUN_1422fa590((uint64_t)(value1), (uint64_t)(2));
  }
  *(int *)(value1 + 0x4c) = *(int *)(value1 + 0x4c) + 2;
  FUN_1421363f0((uint64_t)(argument1 + 0x20), (uint64_t)("SetTabIndex (unused) \n"));
  return;
}
}   // namespace f4m_1421319b0

// @f4 0x142131a40
namespace f4m_142131a40 {
// src: PC_PDB_2019 0x142131a40

namespace Scaleform {
namespace GFx {

class Stream {
private:
    bool PopulateBuffer1();

public:
    virtual ~Stream();
    char pad08[0x20];
    unsigned char CurrentByte;
    unsigned char UnusedBits;
    char pad2A[0x22];
    unsigned int Pos;
    int DataSize;
    int TagOffset;
    int pad58;
    unsigned char* pBuffer;

    int GetTagEndPosition();

    unsigned char ReadU8() {
        UnusedBits = 0;
        if (DataSize - (int)Pos < 1)
            PopulateBuffer1();
        unsigned char value = pBuffer[Pos];
        Pos = Pos + 1;
        return value;
    }
};

class MovieDataDef {
public:
    class LoadTaskData {
    public:
        void SetMetadata(unsigned char*, unsigned int);
    };
};

template <class T>
class LogBase {
public:
    virtual ~LogBase();
    char pad08[8];
    void LogParse(const char*, ...) const;
};

class LoaderTask {
public:
    virtual ~LoaderTask();
    char pad08[0x18];
};

class LoadProcess : public LoaderTask, public LogBase<LoadProcess> {
public:
    char pad30[8];
    MovieDataDef::LoadTaskData* pLoadData;
    char pad40[0x10];
    Stream ProcessInfo;
    char padStream[0x360];
    Stream* pAltStream;

    Stream* GetStream() {
        return pAltStream ? pAltStream : &ProcessInfo;
    }
};

struct GlobalAllocVTable {
    void* pad00[10];
    void* (*allocate)(void*, __int64, unsigned int);
    void* pad58;
    void (*deallocate)(void*, void*);
};
struct GlobalAlloc {
    GlobalAllocVTable* vtbl;
};
extern "C" GlobalAlloc* DAT_146577eb0;
extern "C" char DAT_142ebad00[];

struct TagInfo {
    unsigned int TagType;
    int TagOffset;
    int TagLength;
    int TagDataOffset;
};

void GFx_MetadataLoader(LoadProcess* p, TagInfo const& tagInfo) {
    Stream* stream = p->pAltStream ? p->pAltStream : &p->ProcessInfo;
    int tagEnd = stream->GetTagEndPosition();
    stream = p->pAltStream ? p->pAltStream : &p->ProcessInfo;
    int length = stream->DataSize;
    length -= stream->TagOffset;
    length -= stream->Pos;
    length += tagEnd;

    unsigned char* data = (unsigned char*)DAT_146577eb0->vtbl->allocate(DAT_146577eb0, length + 1, 0);
    if (data) {
        for (int i = 0; i < length; ++i) {
            Stream* current = p->pAltStream ? p->pAltStream : &p->ProcessInfo;
            data[i] = current->ReadU8();
        }

        p->pLoadData->SetMetadata(data, (unsigned int)length);
        int zeroAt = length < 0xff ? length : 0xff;
        data[zeroAt] = 0;
        p->LogParse(DAT_142ebad00, data);
        DAT_146577eb0->vtbl->deallocate(DAT_146577eb0, data);
    }
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142131a40

// @f4 0x142131b70
namespace f4m_142131b70 {
namespace Scaleform {
namespace GFx {

// src: PC_PDB_2019 Scaleform::GFx::Stream
class Stream
{
public:
    // src: PC_PDB_2019 0x14212f200
    uint16_t ReadU16()
    {
        UnusedBits = 0;
        if ((int)(DataSize - Pos) < 2)
            PopulateBuffer(2);
        uint16_t val = (uint16_t)(pBuffer[Pos] | ((uint16_t)pBuffer[Pos + 1] << 8));
        Pos += 2;
        return val;
    }

    uint8_t pad00[0x29];
    uint8_t UnusedBits;      // 0x29
    uint8_t pad2a[0x4c - 0x2a];
    unsigned int Pos;        // 0x4c
    unsigned int DataSize;   // 0x50
    uint8_t pad54[0x60 - 0x54];
    uint8_t* pBuffer;        // 0x60

private:
    // src: PC_PDB_2019 0x1422fa590
    bool PopulateBuffer(int size);
};

struct LoadTaskData_142131b70
{
    uint8_t pad00[0xd0];
    unsigned int FileAttributes;   // 0xd0
};

// src: PC_PDB_2019 Scaleform::GFx::SWFProcessInfo
struct SWFProcessInfo
{
    Stream Stream;
};

// src: PC_PDB_2019 Scaleform::GFx::LoadProcess
class LoadProcess
{
public:
    // src: PC_PDB_2019 0x142136160
    Stream* GetStream() { return pAltStream ? pAltStream : &ProcessInfo.Stream; }

    uint8_t pad00[0x38];
    LoadTaskData_142131b70* pLoadData;   // 0x38
    uint8_t pad40[0x50 - 0x40];
    SWFProcessInfo ProcessInfo;          // 0x50
    uint8_t padStream[0x418 - 0x50 - sizeof(SWFProcessInfo)];
    Stream* pAltStream;                  // 0x418
};

// src: PC_PDB_2019 Scaleform::GFx::TagInfo
struct TagInfo
{
    int TagType;
    int TagOffset;
    int TagLength;
    int TagDataOffset;
};

// src: PC_PDB_2019 0x142131b70
void GFx_FileAttributesLoader(LoadProcess* p, const TagInfo& tagInfo)
{
    p->pLoadData->FileAttributes = p->GetStream()->ReadU16();
}

}
}
}   // namespace f4m_142131b70

// @f4 0x142131e00
namespace f4m_142131e00 {
// Empty stub: returns immediately without touching any state.
void FUN_142131e00() {
}
}   // namespace f4m_142131e00
