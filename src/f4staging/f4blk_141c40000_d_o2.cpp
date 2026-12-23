// src/f4staging/f4blk_141c40000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <math.h>

// @f4 0x141c4d000
namespace f4m_141c4d000 {
typedef void (*Handler)();

// Handler tables indexed by [first kind][second kind].
extern Handler DAT_145c0ab80[][6];
extern Handler DAT_145c0aca0[][6];
extern Handler DAT_145c0adc0[][6];
extern Handler DAT_145c0aee0[][6];
extern Handler DAT_145c0b000[][6];
extern Handler DAT_145c0b480[][6];
extern Handler DAT_145c0b6c0[][6];

void DAT_141c4d440();
void DAT_141c4d4a0();
void DAT_141c4d4b0();
void DAT_141c4d4c0();
void FUN_141c4d180();
void DAT_141c4d480();

// Registers the handlers for one pair of kinds.
void FUN_141c4d000(int first, int second)
{
    DAT_145c0ab80[first][second] = DAT_141c4d440;
    DAT_145c0b480[first][second] = 0;
    DAT_145c0aca0[first][second] = DAT_141c4d4a0;
    DAT_145c0adc0[first][second] = DAT_141c4d4b0;
    DAT_145c0aee0[first][second] = DAT_141c4d4c0;
    DAT_145c0b000[first][second] = FUN_141c4d180;
    DAT_145c0b6c0[first][second] = DAT_141c4d480;
}
}   // namespace f4m_141c4d000

// @f4 0x141c4d090
namespace f4m_141c4d090 {
// Returns a null pointer; nothing to look up yet.
void *FUN_141c4d090()
{
    return 0;
}
}   // namespace f4m_141c4d090

// @f4 0x141c4d0a0
namespace f4m_141c4d0a0 {
class DispatchInterface141c4d0a0_2b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c4d0a0_4a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

void FUN_141c4d0a0(uint64_t arg1, uint64_t arg2)
{
    uint8_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141c4d0a0_2b*>(value1)->Invoke(arg1, 4);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141c4d0a0_4a*>(value5)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1), 1);
    *reinterpret_cast<uint64_t*>(value5 + 0x8) = (*reinterpret_cast<const uint64_t*>(value5 + 0x8) + callResult2);
    const uint8_t value9 = outputValue1;
    *reinterpret_cast<uint8_t*>(arg1 + 0x4) = static_cast<uint8_t>(value9 != 0);
    return;
}
}   // namespace f4m_141c4d0a0

// @f4 0x141c4d120
namespace f4m_141c4d120 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_141c4d120()
{
}
}   // namespace f4m_141c4d120

// @f4 0x141c4d130
namespace f4m_141c4d130 {
class Stream_141c4d130
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual uint64_t Write(const void* data, uint32_t size);

    uint64_t position;      // 0x08
};

struct Data_141c4d130
{
    char pad00[4];
    uint8_t flag;           // 0x04
};

class Saver_141c4d130
{
public:
    void FUN_141c4d130(Data_141c4d130* data);
    void FUN_141c2bfd0(Data_141c4d130* data);

    char pad00[0x3a0];
    Stream_141c4d130* stream;   // 0x3a0
};

void Saver_141c4d130::FUN_141c4d130(Data_141c4d130* data)
{
    FUN_141c2bfd0(data);
    bool flag = data->flag != 0;
    Stream_141c4d130* s = stream;
    s->position += s->Write(&flag, 1);
}
}   // namespace f4m_141c4d130

// @f4 0x141c4d180
namespace f4m_141c4d180 {
// A value carrying a float key and a trailing one-byte flag.
struct FloatKeyedValue {
    float key;
    uint8_t flag;
};

bool FUN_141c2c040(const FloatKeyedValue* lhs, const FloatKeyedValue* rhs);

// Equal when the float keys match and the trailing flags match.
bool FUN_141c4d180(const FloatKeyedValue* lhs, const FloatKeyedValue* rhs) {
    if (!FUN_141c2c040(lhs, rhs))
        return false;
    return lhs->flag == rhs->flag;
}
}   // namespace f4m_141c4d180

// @f4 0x141c4d3b0
namespace f4m_141c4d3b0 {
// FUN_141c4d3b0: bool animation key lookup at time a_time. Uses the first key before the first
// key time and the last key after the last key time; otherwise interpolates through the general
// key search. With no keys it returns the default value.

struct BoolKey
{
    float time;
    bool value;
};

extern bool DAT_145c0bc50;

bool FUN_141c4d1d0(float a_time, BoolKey* a_keys, uint32_t a_keyType, uint32_t a_numKeys, uint32_t* a_lastIndex,
                   uint8_t a_stride);

bool FUN_141c4d3b0(float a_time, BoolKey* a_keys, uint32_t a_keyType, uint32_t a_numKeys, uint8_t a_stride)
{
    if (a_numKeys != 0) {
        if (!(a_time >= a_keys->time)) {
            return a_keys->value;
        }
        uint32_t lastOffset = (a_numKeys - 1) * a_stride;
        char* keyBytes = reinterpret_cast<char*>(a_keys);
        if (a_time > *reinterpret_cast<float*>(keyBytes + lastOffset)) {
            return *reinterpret_cast<bool*>(keyBytes + lastOffset + 4);
        }
        uint32_t lastIndex = 0;
        return FUN_141c4d1d0(a_time, a_keys, a_keyType, a_numKeys, &lastIndex, a_stride);
    }
    return DAT_145c0bc50;
}
}   // namespace f4m_141c4d3b0

// @f4 0x141c4d420
namespace f4m_141c4d420 {
extern int DAT_145c0bc54;
int FUN_141c4cf30(void*);

void* FUN_141c4d420(void* apArg1)
{
    DAT_145c0bc54 = FUN_141c4cf30(apArg1);
    return apArg1;
}
}   // namespace f4m_141c4d420

// @f4 0x141c4d440
namespace f4m_141c4d440 {
// Same code as 0x14104dbb0 (matched). Original name unknown.
float FUN_141c4d440()
{
    return 0.0f;
}
}   // namespace f4m_141c4d440

// @f4 0x141c4d450
namespace f4m_141c4d450 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_141c4d450()
{
}
}   // namespace f4m_141c4d450

// @f4 0x141c4d460
namespace f4m_141c4d460 {
// Same code as 0x1416dcfd0 (matched). Original name unknown.
int FUN_141c4d460()
{
    return 0;
}
}   // namespace f4m_141c4d460

// @f4 0x141c4d470
namespace f4m_141c4d470 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_141c4d470()
{
}
}   // namespace f4m_141c4d470

// @f4 0x141c4d480
namespace f4m_141c4d480 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_141c4d480()
{
}
}   // namespace f4m_141c4d480

// @f4 0x141c4d4a0
namespace f4m_141c4d4a0 {
extern unsigned char DAT_145c0bc50;

void FUN_141c4d4a0(void*, void*, void*, unsigned char* result)
{
    *result = DAT_145c0bc50;
}
}   // namespace f4m_141c4d4a0

// @f4 0x141c4d4b0
namespace f4m_141c4d4b0 {
extern unsigned char DAT_145c0bc50;

void FUN_141c4d4b0(void*, void*, void*, unsigned char* result)
{
    *result = DAT_145c0bc50;
}
}   // namespace f4m_141c4d4b0

// @f4 0x141c4d4c0
namespace f4m_141c4d4c0 {
extern unsigned char DAT_145c0bc50;

void FUN_141c4d4c0(void*, void*, void*, unsigned char* result)
{
    *result = DAT_145c0bc50;
}
}   // namespace f4m_141c4d4c0

// @f4 0x141c4d4d0
namespace f4m_141c4d4d0 {
// src: reasoned name - runtime subsystem initializer that registers callbacks once.
// Global slots bound by their image addresses; declarations only, no definitions here.
extern "C" {
extern uint8_t DAT_145c0bc69;
extern uint8_t DAT_145c0b7f0;
typedef void (*InitFn)();
extern InitFn DAT_145c0aae0;
extern InitFn DAT_145c0b620;
extern InitFn DAT_145c0b1a0;
extern InitFn DAT_145c0b2c0;
extern InitFn DAT_145c0b3e0;
extern InitFn DAT_145c0ad20;
extern InitFn DAT_145c0b080;
extern InitFn DAT_145c0b740;
extern InitFn DAT_145c0b500;
extern InitFn DAT_145c0ac00;
extern InitFn DAT_145c0ae40;
extern InitFn DAT_145c0af60;
void FUN_141c4d610();
void FUN_141c4d840();
void FUN_141c4da20();
void FUN_141c4db10();
void FUN_141c4dc20();
void FUN_141c4ddf0();
void FUN_141c4dfd0();
void FUN_141c4e100();
void FUN_141c4dc80();
}

// src: reasoned name - one-shot initializer that registers the module's callbacks.
int InitializeModuleCallbacks() {
    if (DAT_145c0bc69)
        return 0;

    DAT_145c0bc69 = 1;
    DAT_145c0aae0 = FUN_141c4d610;
    DAT_145c0b7f0 = 0x58;
    DAT_145c0b620 = FUN_141c4d840;
    DAT_145c0ac00 = 0;
    DAT_145c0b1a0 = FUN_141c4da20;
    DAT_145c0ae40 = 0;
    DAT_145c0b2c0 = FUN_141c4db10;
    DAT_145c0af60 = 0;
    DAT_145c0b3e0 = FUN_141c4dc20;
    DAT_145c0ad20 = FUN_141c4ddf0;
    DAT_145c0b080 = FUN_141c4dfd0;
    DAT_145c0b740 = FUN_141c4e100;
    DAT_145c0b500 = FUN_141c4dc80;
    return 1;
}
}   // namespace f4m_141c4d4d0

// @f4 0x141c4d590
namespace f4m_141c4d590 {
// A callback slot in a dispatch table.
typedef void (*Handler)();

// Dispatch tables indexed by source type and target type (six target types per row).
extern Handler DAT_145c0aca0[][6];
extern Handler DAT_145c0ab80[][6];
extern Handler DAT_145c0b000[][6];
extern Handler DAT_145c0adc0[][6];
extern Handler DAT_145c0b6c0[][6];
extern Handler DAT_145c0aee0[][6];
extern Handler DAT_145c0b480[][6];

void FUN_141c4ddf0();
void FUN_141c4dfd0();
void FUN_141c4e100();
void FUN_141c4dc80();

// Registers the handlers for one pair of types.
void FUN_141c4d590(int first, int second)
{
    DAT_145c0aca0[first][second] = FUN_141c4ddf0;
    DAT_145c0ab80[first][second] = 0;
    DAT_145c0b000[first][second] = FUN_141c4dfd0;
    DAT_145c0adc0[first][second] = 0;
    DAT_145c0b6c0[first][second] = FUN_141c4e100;
    DAT_145c0aee0[first][second] = 0;
    DAT_145c0b480[first][second] = FUN_141c4dc80;
}
}   // namespace f4m_141c4d590

// @f4 0x141c4d750
namespace f4m_141c4d750 {
class StreamReader_141c4d750 {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual uint64_t Read(void* buffer, uint32_t size);

    uint64_t unk08;                     
};

class Stream_141c4d750 {
public:
    uint64_t unk000[115];               
    StreamReader_141c4d750* reader;     
};

typedef void* (*MakeFunc_141c4d750)(Stream_141c4d750*, uint32_t);

extern uint8_t DAT_140000000[];

struct Value_141c4d750 {
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint32_t unk10;                     
    uint32_t count[3];                  
    uint32_t type[3];                   
    uint8_t kind[3];                    
    uint8_t unk2f;                      
    void* data[3];                      
};

static inline void ReadBytes_141c4d750(Stream_141c4d750* stream, void* buffer, uint32_t size)
{
    StreamReader_141c4d750* r = stream->reader;
    r->unk08 += r->Read(buffer, size);
}

void FUN_141c4d750(Value_141c4d750* self, Stream_141c4d750* stream)
{
    for (int i = 0; i < 3; ++i) {
        ReadBytes_141c4d750(stream, &self->count[i], 4);
        if (self->count[i] > 0) {
            int type;
            ReadBytes_141c4d750(stream, &type, 4);
            self->type[i] = type;
            self->kind[i] = DAT_140000000[0x5c0b7e0 + type];
            MakeFunc_141c4d750 make = reinterpret_cast<MakeFunc_141c4d750*>(&DAT_140000000[0x5c0aa60])[type];
            self->data[i] = make(stream, self->count[i]);
        }
    }
}
}   // namespace f4m_141c4d750

// @f4 0x141c4d840
namespace f4m_141c4d840 {
class NiStream;
class NiAnimationKey;
typedef void (*SaveFunction)(NiStream&, NiAnimationKey*, unsigned int);
extern "C" SaveFunction DAT_145c0b5a0[];

class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual size_t DoRead(void* pvBuffer, size_t uiBytes);
    virtual size_t DoWrite(const void* pvBuffer, size_t uiBytes);

    size_t Write(const void* pvBuffer, size_t uiBytes)
    {
        size_t uiWritten = DoWrite(pvBuffer, uiBytes);
        m_uiAbsoluteCurrentPos += uiWritten;
        return uiWritten;
    }

    size_t m_uiAbsoluteCurrentPos;
};

class NiStream {
public:
    virtual ~NiStream();
    char pad08[0x390];
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
};

template <class T>
inline void NiStreamSaveBinary(NiStream& stream, const T& value)
{
    stream.m_pkOstr->Write(&value, sizeof(T));
}

class NiAnimationKey {
public:
    enum KeyType { NOINTERP, LINKEY, BEZKEY, TCBKEY, EULERKEY, STEPKEY, NUMKEYTYPES };
    float m_fTime;
};

class NiFloatKey : public NiAnimationKey {
public:
    static SaveFunction GetSaveFunction(KeyType eType) { return DAT_145c0b5a0[eType]; }
    float m_fValue;
};

class NiQuaternion {
public:
    float m_fW, m_fX, m_fY, m_fZ;
};

class NiRotKey : public NiAnimationKey {
public:
    NiQuaternion m_quat;
};

class NiEulerRotKey : public NiRotKey {
protected:
    static void SaveToStream(NiStream& stream, NiAnimationKey* pkKeys, unsigned int uiNumKeys);
public:
    unsigned int m_uiNumKeys[3];
    NiAnimationKey::KeyType m_eType[3];
    unsigned char m_ucSizes[3];
    NiFloatKey* m_apkKeys[3];
    unsigned int m_uiLastIdx[3];
};

// src: PC_PDB_2019 0x141c4d840
void NiEulerRotKey::SaveToStream(NiStream& stream, NiAnimationKey* pkKeys, unsigned int uiNumKeys)
{
    NiEulerRotKey* pkEuler = (NiEulerRotKey*)pkKeys;
    for (unsigned int ui = 0; ui < uiNumKeys; ui++) {
        NiEulerRotKey* pkKey = &pkEuler[ui];
        for (unsigned int uc = 0; uc < 3; uc++) {
            NiStreamSaveBinary(stream, pkKey->m_uiNumKeys[uc]);
            if (pkKey->m_uiNumKeys[uc] > 0) {
                NiStreamSaveBinary(stream, pkKey->m_eType[uc]);
                SaveFunction pfnSave = NiFloatKey::GetSaveFunction(pkKey->m_eType[uc]);
                pfnSave(stream, pkKey->m_apkKeys[uc], pkKey->m_uiNumKeys[uc]);
            }
        }
    }
}
}   // namespace f4m_141c4d840

// @f4 0x141c4d950
namespace f4m_141c4d950 {
struct BinaryOutput {
    virtual ~BinaryOutput();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual size_t DoWrite(const void* data, size_t size) = 0;
    size_t position;

    void Write(const void* data, size_t size) {
        position += DoWrite(data, size);
    }
};

class NiStream {
public:
    uint8_t unknown00[0x3a0];
    BinaryOutput* output;
};

class NiAnimationKey {
public:
    float m_fTime;
};

class NiFloatKey;
typedef void (*SaveFunc)(NiStream&, NiFloatKey*, unsigned int);
extern SaveFunc DAT_145c0b5a0[];

class NiRotKey : public NiAnimationKey {
public:
    float quat[4];
};

class NiEulerRotKey : public NiRotKey {
public:
    unsigned int m_uiNumKeys[3];
    int m_eType[3];
    unsigned char m_ucSizes[3];
    NiFloatKey* m_apkKeys[3];
    unsigned int m_uiLastIdx[3];

    static void SaveBinary(NiStream& stream, NiAnimationKey* pkKey);
};

// src: PC_PDB_2019 0x141c4d950
void NiEulerRotKey::SaveBinary(NiStream& stream, NiAnimationKey* pkKey)
{
    NiEulerRotKey* pkEuler = (NiEulerRotKey*)pkKey;
    for (unsigned int i = 0; i < 3; i++) {
        stream.output->Write(&pkEuler->m_uiNumKeys[i], 4);
        if (pkEuler->m_uiNumKeys[i] > 0) {
            stream.output->Write(&pkEuler->m_eType[i], 4);
            DAT_145c0b5a0[pkEuler->m_eType[i]](stream, pkEuler->m_apkKeys[i], pkEuler->m_uiNumKeys[i]);
        }
    }
}
}   // namespace f4m_141c4d950

// @f4 0x141c4da20
namespace f4m_141c4da20 {
struct NiAnimationKey {
    float m_fTime;
};

struct NiFloatKey;

struct NiRotKey : NiAnimationKey {
    uint8_t pad04[16];
};

struct NiEulerRotKey : NiRotKey {
    unsigned int m_uiNumKeys[3];
    int m_eType[3];
    unsigned char m_ucSizes[3];
    NiFloatKey* m_apkKeys[3];
    unsigned int m_uiLastIdx[3];

    static void Copy(NiAnimationKey* pkNewKey, NiAnimationKey const* pkOrigKey);
};

extern unsigned char DAT_140000000[];

// src: PC_PDB_2019 0x141c4da20
void NiEulerRotKey::Copy(NiAnimationKey* pkNewKey, NiAnimationKey const* pkOrigKey)
{
    NiEulerRotKey* pkNew = reinterpret_cast<NiEulerRotKey*>(pkNewKey);
    const NiEulerRotKey* pkOrig = reinterpret_cast<const NiEulerRotKey*>(pkOrigKey);

    for (int i = 0; i < 3; ++i) {
        pkNew->m_uiNumKeys[i] = pkOrig->m_uiNumKeys[i];
        pkNew->m_eType[i] = pkOrig->m_eType[i];

        unsigned int uiNumKeys = pkOrig->m_uiNumKeys[i];
        if (uiNumKeys != 0) {
            NiFloatKey* (*pfnCreate)(unsigned int) =
                reinterpret_cast<NiFloatKey* (*)(unsigned int)>(
                    *reinterpret_cast<uint64_t*>(DAT_140000000 + 0x5c0b240 + pkOrig->m_eType[i] * 8));
            pkNew->m_apkKeys[i] = pfnCreate(uiNumKeys);

            void (*pfnCopy)(NiFloatKey*, const NiFloatKey*) =
                reinterpret_cast<void (*)(NiFloatKey*, const NiFloatKey*)>(
                    *reinterpret_cast<uint64_t*>(DAT_140000000 + 0x5c0b120 + pkOrig->m_eType[i] * 8));

            for (unsigned int j = 0; j < uiNumKeys; ++j) {
                NiFloatKey* pkNewKeyPtr = reinterpret_cast<NiFloatKey*>(
                    reinterpret_cast<uint8_t*>(pkNew->m_apkKeys[i]) + j * pkNew->m_ucSizes[i]);
                const NiFloatKey* pkOrigKeyPtr = reinterpret_cast<const NiFloatKey*>(
                    reinterpret_cast<const uint8_t*>(pkOrig->m_apkKeys[i]) + j * pkOrig->m_ucSizes[i]);
                pfnCopy(pkNewKeyPtr, pkOrigKeyPtr);
            }
        }
    }
}
}   // namespace f4m_141c4da20

// @f4 0x141c4dc20
namespace f4m_141c4dc20 {
// The animation key base (time only for the array element).  src: PC_PDB_2019
class NiAnimationKey {
public:
    float m_fTime;   // +0x00
};

// src: PC_PDB_2019 0x141c4dc20 (NiEulerRotKey)
class NiEulerRotKey {
public:
    static void DeleteArray(NiAnimationKey* pkKeyArray);
};

// Bethesda's memory-manager front end.  src: traced callees 0x141b0f2e0 /
// 0x141b0f450 (the Deallocate / UpdateInitState pair)
extern "C" void FUN_141b0f450(char* apMemoryManager, int* apiState);
extern "C" void FUN_141b0f2e0(char* apMemoryManager, void* apMemory, bool abFlag);
extern "C" char DAT_1438cc980[];
extern "C" int DAT_1438cce00;

// Frees a Gamebryo array: the allocator header sits 8 bytes before the data.
//
// The header pointer is computed into a local *before* the init-state check.
// That is what makes cl keep it in rbx, spill rbx into the frame's home slot
// (the null path never saves it) and tail-call Deallocate — the game's
// `sub rsp,0x28` / `mov [rsp+0x20],rbx` / `lea rbx,[rcx-8]` / `jmp` shape.
// Computing `(char*)p - 8` inline at the call instead keeps the original
// pointer in rbx and ends in `call` + `pop rbx`.
inline void NiFree(void* apMemory)
{
    if (apMemory)
    {
        void* pHeader = (char*)apMemory - 8;

        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(DAT_1438cc980, pHeader, false);
    }
}

void NiEulerRotKey::DeleteArray(NiAnimationKey* pkKeyArray)
{
    NiFree(pkKeyArray);
}
}   // namespace f4m_141c4dc20

// @f4 0x141c4dc80
namespace f4m_141c4dc80 {
struct NiFloatKey; // src: PDB 1.10.155

struct NiQuaternion // src: PDB 1.10.155
{
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

struct NiRotKey // src: PDB 1.10.155
{
    float m_fTime;        // +0x0
    NiQuaternion m_quat;  // +0x4
};

struct NiEulerRotKey : NiRotKey // src: PDB 1.10.155
{
    unsigned int m_uiNumKeys[3];  // +0x14
    int m_eType[3];               // +0x20
    unsigned char m_ucSizes[3];   // +0x2c
    char pad2F;                   // +0x2f
    NiFloatKey* m_apkKeys[3];     // +0x30
    unsigned int m_uiLastIdx[3];  // +0x48
};

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern unsigned char DAT_145c0b480[];

void FUN_141b0f450(void* manager, unsigned* initFence); // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void FUN_141ba8a70(NiQuaternion* quaternion, float a, float b, float c, float d); // NiQuaternion::NiQuaternion  // src: PDB 1.10.155

typedef bool (__fastcall *InsertFn)(float fTime, NiFloatKey** keys, unsigned int* numKeys);

bool __fastcall FUN_141c4dc80(float fTime, NiFloatKey** pkKeys, unsigned int* uiNumKeys)
{
    if (*uiNumKeys == 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        void* block = ((MemoryManager*)DAT_1438cc980)->Allocate(0x60, 0, false);
        NiEulerRotKey* key;
        if (block != nullptr)
        {
            *(int*)block = 1;
            key = (NiEulerRotKey*)((char*)block + 8);
            key->m_fTime = -1.0f;
            FUN_141ba8a70(&key->m_quat, 0.0f, 0.0f, 0.0f, 0.0f);
            key->m_uiNumKeys[0] = 0;
            key->m_uiNumKeys[1] = 0;
            key->m_uiNumKeys[2] = 0;
            key->m_apkKeys[0] = nullptr;
            key->m_apkKeys[1] = nullptr;
            key->m_apkKeys[2] = nullptr;
            key->m_eType[0] = 0;
            key->m_eType[1] = 0;
            key->m_eType[2] = 0;
            key->m_uiLastIdx[0] = 0;
            key->m_uiLastIdx[1] = 0;
            key->m_uiLastIdx[2] = 0;
            key->m_ucSizes[0] = 0;
            key->m_ucSizes[1] = 0;
            key->m_ucSizes[2] = 0;
        }
        else
            key = nullptr;
        *pkKeys = (NiFloatKey*)key;
        *uiNumKeys = 1;
    }

    NiEulerRotKey* key = (NiEulerRotKey*)*pkKeys;
    bool anyInserted = false;
    InsertFn* inserts = (InsertFn*)DAT_145c0b480;
    for (int channel = 3; channel != 0; --channel)
    {
        NiFloatKey* floatKeys = key->m_apkKeys[3 - channel];
        unsigned int numKeys = key->m_uiNumKeys[3 - channel];
        if (numKeys != 0)
        {
            InsertFn fn = inserts[key->m_eType[3 - channel]];
            if (fn(fTime, &floatKeys, &numKeys))
                anyInserted = true;
            key->m_uiNumKeys[3 - channel] = numKeys;
            key->m_apkKeys[3 - channel] = floatKeys;
            key->m_uiLastIdx[3 - channel] = 0;
        }
    }
    return anyInserted ? true : false;
}
}   // namespace f4m_141c4dc80

// @f4 0x141c4ddf0
namespace f4m_141c4ddf0 {
// src: PC_PDB_2019 0x141c4ddf0 (function name)
// src: PDB 1.10.155 (class, member, method, parameter, local and enumerator names, layouts)

// src: PDB 1.10.155 (NiSinCos and its parameters; the game keeps an out-of-line copy at 0x14005f580)
inline void NiSinCos(float fRadians, float& fSin, float& fCos)
{
    fSin = sinf(fRadians);
    fCos = cosf(fRadians);
}

// src: PDB 1.10.155 (members, SetValues)
class NiQuaternion
{
public:
    void SetValues(float w, float x, float y, float z)
    {
        m_fW = w;
        m_fX = x;
        m_fY = y;
        m_fZ = z;
    }

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// src: PDB 1.10.155 (member, KeyType and its enumerators)
class NiAnimationKey
{
public:
    enum KeyType
    {
        NOINTERP = 0,
        LINKEY = 1,
        BEZKEY = 2,
        TCBKEY = 3,
        EULERKEY = 4,
        STEPKEY = 5,
        NUMKEYTYPES = 6
    };

    float m_fTime;
};

// src: PDB 1.10.155 (base, member, GenInterp and its parameters)
class NiFloatKey : public NiAnimationKey
{
public:
    static float GenInterp(float fTime, NiFloatKey* pkKeys, KeyType eType, unsigned int uiNumKeys,
                           unsigned int& uiLastIdx, unsigned char ucSize);

    float m_fValue;
};

// src: PDB 1.10.155 (base, member)
class NiRotKey : public NiAnimationKey
{
public:
    NiQuaternion m_quat;
};

// src: PDB 1.10.155 (base, members, Interpolate and its parameters)
class NiEulerRotKey : public NiRotKey
{
public:
    unsigned int m_uiNumKeys[3];
    NiAnimationKey::KeyType m_eType[3];
    unsigned char m_ucSizes[3];
    NiFloatKey* m_apkKeys[3];
    unsigned int m_uiLastIdx[3];

protected:
    static void Interpolate(float fTime, const NiAnimationKey* pkKey0, const NiAnimationKey* pkKey1, void* pkResult);
};

// The rotation at fTime of an Euler key, which holds one float curve per axis (an axis without keys stays at 0): the
// three angles become a quaternion, rotating about x, then y, then z.
void NiEulerRotKey::Interpolate(float fTime, const NiAnimationKey* pkKey0, const NiAnimationKey* pkKey1,
                                void* pkResult)
{
    NiEulerRotKey* euler = (NiEulerRotKey*)pkKey0;
    float angles[3];
    for (unsigned int dimension = 0; dimension < 3; dimension++)
    {
        if (euler->m_uiNumKeys[dimension] == 0)
        {
            angles[dimension] = 0.0f;
        }
        else
        {
            angles[dimension] = NiFloatKey::GenInterp(fTime, euler->m_apkKeys[dimension],
                                                      euler->m_eType[dimension], euler->m_uiNumKeys[dimension],
                                                      euler->m_uiLastIdx[dimension], euler->m_ucSizes[dimension]);
        }
    }

    // the product of the three half-angle rotations
    float sinX, cosX, sinY, cosY, sinZ, cosZ;
    NiSinCos(angles[0] * 0.5f, sinX, cosX);
    NiSinCos(angles[1] * 0.5f, sinY, cosY);
    NiSinCos(angles[2] * 0.5f, sinZ, cosZ);

    static_cast<NiQuaternion*>(pkResult)->SetValues(cosZ * cosY * cosX + sinZ * sinY * sinX,
                                                    cosZ * cosY * sinX - sinZ * sinY * cosX,
                                                    cosZ * sinY * cosX + sinZ * cosY * sinX,
                                                    -cosZ * sinY * sinX + sinZ * cosY * cosX);
}
}   // namespace f4m_141c4ddf0

// @f4 0x141c4dfd0
namespace f4m_141c4dfd0 {
class NiQuaternion
{
public:
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

class NiAnimationKey
{
public:
    enum KeyContent
    {
        FLOATKEY,
        POSKEY,
        ROTKEY,
        COLORKEY,
        TEXTKEY,
        BOOLKEY,
        NUMKEYCONTENTS
    };

    enum KeyType
    {
        NOINTERP,
        LINKEY,
        BEZKEY,
        TCBKEY,
        EULERKEY,
        STEPKEY,
        NUMKEYTYPES
    };

    typedef bool (*EqualFunction)(const NiAnimationKey& key0, const NiAnimationKey& key1);

    static EqualFunction GetEqualFunction(KeyContent eContent, KeyType eType);

    NiAnimationKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize) const
    {
        return (NiAnimationKey*)((char*)this + uiIndex * ucKeySize);
    }

    float m_fTime;

};

// Equality functions indexed by content * NUMKEYTYPES + type.
extern NiAnimationKey::EqualFunction DAT_145c0b000[];

inline NiAnimationKey::EqualFunction NiAnimationKey::GetEqualFunction(KeyContent eContent, KeyType eType)
{
    return DAT_145c0b000[eContent * NUMKEYTYPES + eType];
}

class NiFloatKey : public NiAnimationKey
{
public:
    static EqualFunction GetEqualFunction(KeyType eType)
    {
        return NiAnimationKey::GetEqualFunction(FLOATKEY, eType);
    }

    NiFloatKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize) const
    {
        return (NiFloatKey*)NiAnimationKey::GetKeyAt(uiIndex, ucKeySize);
    }
};

class NiRotKey : public NiAnimationKey
{
public:
    NiQuaternion m_quat;
};

class NiEulerRotKey : public NiRotKey
{
public:
    static bool Equal(const NiAnimationKey& key0, const NiAnimationKey& key1);

    unsigned int m_uiNumKeys[3];
    NiAnimationKey::KeyType m_eType[3];
    unsigned char m_ucSizes[3];
    NiFloatKey* m_apkKeys[3];
    unsigned int m_uiLastIdx[3];
};

// src: PC_PDB_2019 0x141c4dfd0
bool NiEulerRotKey::Equal(const NiAnimationKey& key0, const NiAnimationKey& key1)
{
    const NiEulerRotKey& eul0 = (const NiEulerRotKey&)key0;
    const NiEulerRotKey& eul1 = (const NiEulerRotKey&)key1;

    for (unsigned int i = 0; i < 3; i++)
    {
        if (eul0.m_uiNumKeys[i] != eul1.m_uiNumKeys[i])
            return false;
        if (eul0.m_eType[i] != eul1.m_eType[i])
            return false;
        if (eul0.m_ucSizes[i] != eul1.m_ucSizes[i])
            return false;

        if (eul0.m_uiNumKeys[i])
        {
            NiAnimationKey::EqualFunction equal = NiFloatKey::GetEqualFunction(eul0.m_eType[i]);
            for (unsigned int ui = 0; ui < eul0.m_uiNumKeys[i]; ui++)
            {
                if (!equal(*eul0.m_apkKeys[i]->GetKeyAt(ui, eul0.m_ucSizes[i]),
                        *eul1.m_apkKeys[i]->GetKeyAt(ui, eul1.m_ucSizes[i])))
                {
                    return false;
                }
            }
        }
    }

    return true;
}
}   // namespace f4m_141c4dfd0
