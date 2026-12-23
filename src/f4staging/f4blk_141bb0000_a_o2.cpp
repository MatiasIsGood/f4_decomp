// src/f4staging/f4blk_141bb0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <string.h>
#include <type_traits>

// @f4 0x141bba070
namespace f4m_141bba070 {
extern unsigned char DAT_142c49db8[];
extern __declspec(thread) unsigned char DAT_146a8cb00[];
int FUN_141b10d80(__int64, __int64, int, int);
void FUN_141bb9fe0(__int64);

int FUN_141bba070(__int64 a0)
{
    struct { __int64 q[2]; } lframe;
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    unsigned int v1007;
    __int64 v1008;
    __int64 v1013;
    unsigned int v1023;
    unsigned int v1025;
    __int64 v1027;
    __int64 v1028;
    __int64 v1029;
    unsigned int v1030;
    __int64 v1031;
    unsigned int v1036;
    __int64 v1045;
    __int64 v1046;
    __int64 v1047;
    unsigned int v1048;
    int v_lh0;
    unsigned int v1049;
    unsigned int v1050;
    __int64 v1051;
    __int64 t9;
    v1003 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 920));
    v1004 = (__int64)((__int64)(a0));
    v1005 = (__int64)((__int64)&v_lh0);
    v1006 = (__int64)(*(__int64*)((char*)(v1003)));
    v1007 = (unsigned int)((int)4);
    v1008 = (__int64)(v1003);
    v1013 = (__int64)((__int64 (*)(__int64, __int64, int))(*(__int64*)((char*)(v1006) + 40)))((__int64)(v1008), (__int64)(v1005), (int)((int)(v1007)));
    v1023 = (unsigned int)((int)4);
    *(__int64*)((char*)(v1003) + 8) += v1013;
    v1025 = (unsigned int)((int)2816);
    v1027 = (__int64)((__int64)&lframe);
    v1028 = (__int64)((__int64)(*(__int64*)DAT_146a8cb00));
    v1029 = (__int64)((__int64)DAT_142c49db8);
    v1030 = (unsigned int)(*(int*)((char*)(v1028) + 16));
    v1031 = (__int64)(v1028 + (__int64)24);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1029);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1028);
    v1036 = (int)FUN_141b10d80((__int64)(v1031), (__int64)(v1027), (int)((int)(v1030)), (int)((int)(v1023)));
    if (v1036 != (unsigned int)(-1)) {
        v1045 = (unsigned int)(v1036);
        v1046 = (__int64)(*(__int64*)((char*)(v1028) + 8));
        t9 = (__int64)(v1045 << (int)2);
        v1047 = (__int64)(v1046 + t9);
        if (v1047 != (__int64)0) {
            v1048 = (unsigned int)(v_lh0);
            *(int*)((char*)(v1047)) = (int)(v1048);
        }
    }
    v1049 = (unsigned int)(v_lh0);
    v1050 = (unsigned int)((unsigned int)0);
    if (v1049 != (unsigned int)0) {
        do {
            v1051 = (__int64)(v1004);
            FUN_141bb9fe0((__int64)(v1051));
            v1049 = (unsigned int)(v_lh0);
            v1050 = (unsigned int)(v1050 + (unsigned int)1);
        } while (v1050 < v1049);
    }
    return (int)((int)(v1049));
}
}   // namespace f4m_141bba070

// @f4 0x141bba130
namespace f4m_141bba130 {
class DispatchInterface141bba130_25 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_141bba130(uint64_t arg1)
{
    uint32_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x398);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141bba130_25*>(value1)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1), 4);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    const uint32_t value5 = outputValue1;
    if (!(value5 != 0xffffffffu)) {
        return static_cast<uint64_t>(0);
    }
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x320);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value6 + (static_cast<uint64_t>(value5) * 8));
    return value7;
}
}   // namespace f4m_141bba130

// @f4 0x141bba1a0
namespace f4m_141bba1a0 {
// TLS index for the game's thread-local block  // src: PDB 1.10.155
extern "C" unsigned DAT_1467347b4;

// Thread-local NiStream link ID table at .tls offset 0xb08
// The pointer at this offset points to a struct whose offset+8 holds the uint32_t array
struct NiStreamLinkTable
{
    char pad0[8];
    uint32_t* pLinkIDs;  // 0x8
};

extern __declspec(thread) NiStreamLinkTable* DAT_146a8cb08;

// NiStream class (partial, fields used by this function)  // src: PDB 1.10.155
struct NiStream
{
    char pad0[0x320];
    void** m_kObjects;      // 0x320 (NiTLargeObjectArray of NiPointer<NiObject>)
    char pad328[0x80];
    unsigned int m_uiLinkIndex;  // 0x3a8
};

// NiPointer<NiObject> wrapper  // src: PDB 1.10.155
struct NiPointer_NiObject
{
    void* m_pObject;
};

// NiStream::GetObjectFromLinkID  // src: PDB 1.10.155
void* FUN_141bba1a0(NiStream* self)
{
    unsigned int linkIndex = self->m_uiLinkIndex;
    self->m_uiLinkIndex = linkIndex + 1;

    NiStreamLinkTable* pLinkTable = DAT_146a8cb08;
    uint32_t* pLinkIDs = pLinkTable->pLinkIDs;
    unsigned int linkID = pLinkIDs[linkIndex];

    if (linkID == 0xffffffff)
        return nullptr;

    NiPointer_NiObject* pObject = &((NiPointer_NiObject*)self->m_kObjects)[linkID];
    return pObject->m_pObject;
}
}   // namespace f4m_141bba1a0

// @f4 0x141bba200
namespace f4m_141bba200 {
extern __declspec(thread) void *DAT_146a8cb00;

uint32_t FUN_141bba200(void *object) {
  char *bytes = static_cast<char *>(object);
  uint32_t index = *reinterpret_cast<uint32_t *>(bytes + 0x3ac);
  *reinterpret_cast<uint32_t *>(bytes + 0x3ac) = index + 1;
  void *entry = DAT_146a8cb00;
  uint32_t *values =
      *reinterpret_cast<uint32_t **>(static_cast<char *>(entry) + 8);
  return values[index];
}
}   // namespace f4m_141bba200

// @f4 0x141bba240
namespace f4m_141bba240 {
// The allocator behind BSScrapArray: the per-thread scratch array. The block
// lives at +0x08, the count in the shared BSTArrayBase tail.
class BSScrapArrayAllocator {
public:
    void* unk00;        // +0x00
    void* data;         // +0x08
    uint32_t capacity;  // +0x10
    uint32_t unk14;     // +0x14
    BSTArrayBase base;  // +0x18

    // Appends one 32-bit value to the current thread's scratch array.
    void Add(uint32_t value);
};

// The current thread's scratch array.  src: reasoned name (thread-local at SECREL 0xb00)
extern __declspec(thread) BSScrapArrayAllocator* DAT_146a8cb00;

void BSScrapArrayAllocator::Add(uint32_t value)
{
    BSScrapArrayAllocator* array = DAT_146a8cb00;

    uint32_t index = array->base.AddUninitialized(
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(array), array->capacity, sizeof(uint32_t));
    if (index != 0xffffffffu) {
        uint32_t* slot = (uint32_t*)((char*)array->data + index * sizeof(uint32_t));
        if (slot)
            *slot = value;
    }
}
}   // namespace f4m_141bba240

// @f4 0x141bba2c0
namespace f4m_141bba2c0 {
struct Holder {
    uint8_t data[0x1d0];
    uint32_t flags;
    uint32_t unused;
    void* inlineData[1];

    void* Get(uint32_t index);
};

void* Holder::Get(uint32_t index)
{
    void** base;
    if (flags & 0x80000000) {
        base = (void**)((uint8_t*)this + 0x1d8);
    } else {
        base = *(void***)((uint8_t*)this + 0x1d8);
    }
    return base[index];
}

void* FUN_141bba2c0(Holder* obj, uint32_t index)
{
    return obj->Get(index);
}
}   // namespace f4m_141bba2c0

// @f4 0x141bba2f0
namespace f4m_141bba2f0 {
// A group descriptor: the stream keeps one pointer to each group it has loaded.
class NiObjectGroup {
public:
    unsigned int m_uiSize;
    unsigned int m_uiReserved0;
    void* m_pvBuffer;
    void* m_pvFree;
    unsigned int m_uiRefCount;
    unsigned int m_uiReserved1;
};

// The stream's small group table: up to four descriptors are kept inline, while a larger
// table is held in a separate allocation. The upper bit of m_uiFlags selects inline storage.
class GroupTable {
public:
    unsigned int m_uiFlags;
    unsigned int m_uiReserved;
    union {
        NiObjectGroup* m_apInline[4];
        NiObjectGroup** m_ppHeap;
    };
    unsigned int m_uiSize;
    unsigned int m_uiReserved2;

    unsigned int Count() const { return m_uiSize; }

    NiObjectGroup* At(unsigned int uiIndex) const
    {
        NiObjectGroup** pp = (m_uiFlags >> 31) ? const_cast<NiObjectGroup**>(m_apInline) : m_ppHeap;
        return pp[uiIndex];
    }
};

// The subset of NiStream needed here; the group table begins at offset 0x1d0.
class NiStream {
public:
    char m_acBeforeGroups[0x1d0];
    GroupTable m_kGroups;
    char m_acAfterGroups[0x4f8];

    unsigned int GetIDFromGroup(NiObjectGroup* pkGroup) const;
};

// src: PC_PDB_2019 0x141bba2f0
unsigned int NiStream::GetIDFromGroup(NiObjectGroup* pkGroup) const
{
    for (unsigned int uiIndex = 0; uiIndex < m_kGroups.Count(); ++uiIndex)
    {
        if (pkGroup == m_kGroups.At(uiIndex))
            return uiIndex;
    }
    return 0;
}
}   // namespace f4m_141bba2f0

// @f4 0x141bba340
namespace f4m_141bba340 {
class Type_145c0a220;

class Type_145c0a220
{

public:
	virtual void V0();
	virtual void V1();
};

extern Type_145c0a220* DAT_145c0a220;

void FUN_141bba340()
{
	DAT_145c0a220->V1();
}
}   // namespace f4m_141bba340

// @f4 0x141bba360
namespace f4m_141bba360 {
class Type_145c0a220;

class Type_145c0a220
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
};

extern Type_145c0a220* DAT_145c0a220;

void FUN_141bba360()
{
	DAT_145c0a220->V2();
}
}   // namespace f4m_141bba360

// @f4 0x141bba380
namespace f4m_141bba380 {
// Does nothing (an empty override or callback).
void FUN_141bba380()
{
}
}   // namespace f4m_141bba380

// @f4 0x141bba390
namespace f4m_141bba390 {
extern void* DAT_145c0a208;
void FUN_141bbf360(void*, void*, void*);

int FUN_141bba390(void* apArg1, void* apArg2)
{
    FUN_141bbf360(DAT_145c0a208, apArg1, apArg2);
    return 0;
}
}   // namespace f4m_141bba390

// @f4 0x141bba3c0
namespace f4m_141bba3c0 {
extern void* DAT_145c0a208;
void FUN_141bbee30(void*, void*);

void FUN_141bba3c0(void* apArg1)
{
    FUN_141bbee30(DAT_145c0a208, apArg1);
}
}   // namespace f4m_141bba3c0

// @f4 0x141bba3e0
namespace f4m_141bba3e0 {
extern void* DAT_145c0a210;
void FUN_141bbe090(void* manager, void* const* item);

void FUN_141bba3e0(void* item)
{
    FUN_141bbe090(DAT_145c0a210, &item);
}
}   // namespace f4m_141bba3e0

// @f4 0x141bba410
namespace f4m_141bba410 {
struct StreamArr {
    uint8_t unk00[8];
    void** data8;
    uint16_t unk10;
    uint16_t count12;
    uint16_t active14;
};

extern "C" StreamArr* DAT_145c0a210;

// src: PC_PDB_2019 0x141bba410
void target_141bba410(void* fn) {
    StreamArr* arr = DAT_145c0a210;
    uint16_t n = arr->count12;
    for (uint32_t i = 0; i < n; ++i) {
        if (arr->data8[i] == fn) {
            if (i < n) {
                void* p = arr->data8[i];
                arr->data8[i] = nullptr;
                if (p) {
                    --arr->active14;
                }
                if (i == static_cast<uint16_t>(arr->count12 - 1)) {
                    arr->count12 = static_cast<uint16_t>(arr->count12 - 1);
                }
            }
            return;
        }
    }
}
}   // namespace f4m_141bba410

// @f4 0x141bba5b0
namespace f4m_141bba5b0 {
class DispatchInterface141bba5b0_32 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface141bba5b0_18 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern uint64_t DAT_145c0a208;
extern uint64_t DAT_145c0a210;

void FUN_141bba5b0()
{
    const uint64_t value1 = DAT_145c0a208;
    if (value1 == 0) {
        const uint64_t value2 = DAT_145c0a210;
        if (value2 == 0) {
            return;
        }
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2);
        reinterpret_cast<DispatchInterface141bba5b0_32*>(value2)->Invoke(1);
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
    reinterpret_cast<DispatchInterface141bba5b0_18*>(value1)->Invoke(1);
    const uint64_t value4 = DAT_145c0a210;
    if (value4 == 0) {
        return;
    }
    reinterpret_cast<DispatchInterface141bba5b0_32*>(value4)->Invoke(1);
    return;
}
}   // namespace f4m_141bba5b0

// @f4 0x141bba5f0
namespace f4m_141bba5f0 {
typedef void* (*Callback_141bba5f0)();

struct Node_141bba5f0
{
    Node_141bba5f0* next;       // 0x00
    void* key;                  // 0x08
    Callback_141bba5f0 value;   // 0x10
};

class Table_141bba5f0
{
public:
    virtual void v0();
    virtual uint32_t Hash(void* key);
    virtual bool Equals(void* key, void* other);

    void* pad08;
    Node_141bba5f0** buckets;   // 0x10
};

extern Table_141bba5f0* DAT_145c0a208;

void* FUN_141bba5f0(void* key)
{
    Table_141bba5f0* table = DAT_145c0a208;
    uint32_t index = table->Hash(key);
    for (Node_141bba5f0* node = table->buckets[index]; node; node = node->next)
    {
        if (table->Equals(key, node->key))
            return node->value();
    }
    return 0;
}
}   // namespace f4m_141bba5f0

// @f4 0x141bba680
namespace f4m_141bba680 {
struct FileSettings
{
    std::aligned_storage<0x5f0, 8>::type fileState;
    char path[260];

    void FUN_141bba680(const char* sourcePath);
};

void FUN_141b3e530(char* path);

void FileSettings::FUN_141bba680(const char* sourcePath)
{
    if (sourcePath && *sourcePath)
    {
        strncpy_s(path, sizeof(path), sourcePath, sizeof(path) - 1);
        FUN_141b3e530(path);
    }
    else
    {
        path[0] = '\0';
    }
}
}   // namespace f4m_141bba680

// @f4 0x141bba6e0
namespace f4m_141bba6e0 {
extern uint8_t DAT_145c0a218;

uint8_t FUN_141bba6e0(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = DAT_145c0a218;
    if (!(value1 == 0)) {
        static_cast<uint32_t>(strncpy_s(reinterpret_cast<char*>(arg2), static_cast<size_t>(0x104), reinterpret_cast<const char*>(arg1 + 0x5f0), static_cast<size_t>(static_cast<uint32_t>(static_cast<uint64_t>(0x104) - 0x1))));
        DAT_145c0a218 = 0;
        return 1;
    }
    return 0;
}
}   // namespace f4m_141bba6e0

// @f4 0x141bba730
namespace f4m_141bba730 {
struct NifInput {
    virtual ~NifInput();
    virtual void seekRelative();
    virtual void seekAbsolute();
    virtual void position();
    virtual void size();
    virtual size_t readBytes(void* destination, size_t count);
    size_t bytesRead;

    void read(void* destination, unsigned count) {
        bytesRead += readBytes(destination, count);
    }
};

struct NifHeaderState {
    void* dispatch;
    unsigned bsVersion;
    char author[64];
    char processScript[64];
    char exportScript[64];
    char maxFilePath[308];
    unsigned version;
    unsigned userVersion;
    char streamTables[0x110];
    char objects[0x80];
    NifInput* input;
    char streamState[0x148];
    unsigned error;
    char message[260];

    bool fail(unsigned code, const char* reason) {
        error = code;
        strcpy_s(message, sizeof(message), reason);
        return false;
    }
};

extern unsigned DAT_1438490ac, DAT_1438490b0, DAT_145c0a230, DAT_1438490b4;
extern void FUN_141b3f1f0(NifInput*, char*, unsigned);
extern void FUN_141b96230(void*, unsigned);

bool FUN_141bba730(NifHeaderState* state) {
    char header[128];
    FUN_141b3f1f0(state->input, header, sizeof(header));
    if (!strstr(header, "File Format"))
        return state->fail(2, "Not a NIF file");

    state->input->read(&state->version, 4);
    if (state->version < DAT_1438490ac)
        return state->fail(3, "NIF version is too old.");
    if (state->version > DAT_1438490b0)
        return state->fail(4, "Unknown NIF version.");

    unsigned char endian = 1;
    if (state->version >= 0x14000003) {
        state->input->read(&endian, 1);
        if (endian != 1)
            return state->fail(6, "Endian mismatch.");
    }
    if (state->version >= 0x0a000108) {
        state->input->read(&state->userVersion, 4);
        if (state->version == 0x0a000165)
            state->userVersion = 1;
    }
    if (state->userVersion < DAT_145c0a230)
        return state->fail(3, "NIF user defined version is too old.");
    if (state->userVersion > DAT_1438490b4)
        return state->fail(4, "Unknown NIF user defined version.");

    unsigned objectCount;
    state->input->read(&objectCount, 4);
    FUN_141b96230(state->objects, objectCount);
    state->bsVersion = 0;
    if (state->version > 0x0a000100 && (state->version <= 0x0a000108 || state->userVersion)) {
        if (state->version > 0x0a000101) {
            state->input->read(&state->bsVersion, 4);
            if (state->version == 0x0a000102)
                state->version = 0x0a000101;
        }
        unsigned char length;
        state->input->read(&length, 1);
        state->input->read(state->author, length);
        state->input->read(&length, 1);
        state->input->read(state->processScript, length);
        state->input->read(&length, 1);
        state->input->read(state->exportScript, length);
        if (state->bsVersion >= 103) {
            state->input->read(&length, 1);
            state->input->read(state->maxFilePath, length);
        }
        if (state->bsVersion < 72)
            return state->fail(3, "NIF BSversion is too old");
        if (state->bsVersion > 130)
            return state->fail(4, "NIF BSversion is newer than is currently supported!");
    }
    return true;
}
}   // namespace f4m_141bba730

// @f4 0x141bbab10
namespace f4m_141bbab10 {
struct NiBinaryStream {
    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(ptrdiff_t offset) = 0;
    virtual size_t GetPosition() const;
    struct BufferInfo;
    virtual void GetBufferInfo(BufferInfo& info);
    virtual size_t DoRead(void* data, size_t size) = 0;
    virtual size_t DoWrite(const void* data, size_t size) = 0;
    size_t position;

    bool WriteBytes(const void* data, unsigned int size) {
        size_t written = DoWrite(data, size);
        position += written;
        return written == size;
    }

    template<class T>
    void Write(const T& value) {
        WriteBytes(&value, sizeof(value));
    }
};

void FUN_141b3f290(NiBinaryStream* output, const char* text);
extern const char DAT_142e17538[];
extern uint32_t DAT_1438490b0;
extern uint32_t DAT_1438490b4;
extern const uint32_t DAT_142e17104;

struct BSStreamHeader {
    uint32_t version;
    char author[64];
    char processScript[64];
    char exportScript[64];
    char maxFilePath[260];
};

class NiStream {
public:
    void* vtable;
    BSStreamHeader header;
    uint8_t streamState[0x32c - 0x1d0];
    uint32_t objectCount;
    uint8_t objectState[0x3a0 - 0x330];
    NiBinaryStream* output;

    void SaveHeader();
};

// src: CommonLibF4 NiStream slot 0x0D and BSStreamHeader fields, Gamebryo header string.
void NiStream::SaveHeader()
{
    uint8_t littleEndian = 1;
    FUN_141b3f290(output, DAT_142e17538);
    output->Write(DAT_1438490b0);
    output->Write(littleEndian);
    output->Write(DAT_1438490b4);
    {
        uint32_t count = objectCount;
        output->Write(count);
    }
    if (DAT_1438490b4) {
        output->Write(DAT_142e17104);
        uint8_t length = static_cast<uint8_t>(strlen(header.author) + 1);
        output->Write(length);
        output->WriteBytes(header.author, length);

        length = static_cast<uint8_t>(strlen(header.processScript) + 1);
        output->Write(length);
        output->WriteBytes(header.processScript, length);

        length = static_cast<uint8_t>(strlen(header.exportScript) + 1);
        output->Write(length);
        output->WriteBytes(header.exportScript, length);

        length = static_cast<uint8_t>(strlen(header.maxFilePath) + 1);
        output->Write(length);
        output->WriteBytes(header.maxFilePath, length);
    }
}
}   // namespace f4m_141bbab10
