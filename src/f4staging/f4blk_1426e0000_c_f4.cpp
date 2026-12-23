// src/f4staging/f4blk_1426e0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <new>

// @f4 0x1426ec220
namespace f4m_1426ec220 {
// Papyrus save game: writes one script object. Packs its flag bits into a
// byte, writes its type and flag word, its optional bound data, then every
// variable value, reporting a failed write to the error log.

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextSlot
{
    explicit ContextSlot(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

class BSFixedString {
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    void* data;
};

struct CachedString_FUN_141b41ca0 {
    CachedString_FUN_141b41ca0();
    BSFixedString str;
};

const char* FUN_141b41fe0(const BSFixedString* s);

class ErrorMessageCore_FUN_14270a120 {
public:
    ErrorMessageCore_FUN_14270a120();
    virtual void Unk00();
};

class ErrorMessage_FUN_14270a140 : public ErrorMessageCore_FUN_14270a120 {
public:
    ~ErrorMessage_FUN_14270a140();
};

namespace BSScript {
namespace Internal {
template <class T>
class CachedErrorMessageImpl : public ErrorMessage_FUN_14270a140 {
public:
    CachedErrorMessageImpl(T m) : message(m) {}
    virtual void Unk00();
    T message;                              // +0x08
    CachedString_FUN_141b41ca0 cached;      // +0x10
};
}
}

typedef BSScript::Internal::CachedErrorMessageImpl<char*> ErrorText;

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

struct SaveBuffer {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* cur;                           // +0x10
};

class SaveStream;
int FUN_140466520(SaveStream* stream, uint32_t size);
int FUN_1404447e0(SaveStream* stream, uint32_t value);

class SaveStream {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual int WriteBytes(uint32_t size, const void* data);

    bool CanBuffer() const { return buffered && buffer; }
    template <class T>
    void Put(const T& value)
    {
        SaveBuffer* out = buffer;
        *(T*)out->cur = value;
        out->cur += sizeof(T);
    }
    template <class T>
    bool Write(const T& value)
    {
        if (CanBuffer()) {
            if (FUN_140466520(this, sizeof(T)) != 0)
                return false;
            Put(value);
            return true;
        }
        return WriteBytes(sizeof(T), &value) == 0;
    }
    uint64_t unk08;
    SaveBuffer* buffer;                     // +0x10
    bool buffered;                          // +0x18
};

class ErrorLog {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V0a(); virtual void V0b();
    virtual void V0c(); virtual void V0d(); virtual void V0e(); virtual void V0f();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V1a(); virtual void V1b();
    virtual void V1c(); virtual void V1d(); virtual void V1e(); virtual void V1f();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V2a(); virtual void V2b();
    virtual void V2c(); virtual void V2d(); virtual void V2e(); virtual void V2f();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33();
    virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37();
    virtual void V38(); virtual void V39(); virtual void V3a(); virtual void V3b();
    virtual void V3c();
    virtual void PostError(ErrorText& error, int severity);   // +0x1e8
};

class ObjectHandlePolicy {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V0a(); virtual void V0b();
    virtual void V0c(); virtual void V0d(); virtual void V0e();
    virtual void GetTypeName(uint64_t handle, BSFixedString* out);   // +0x78
};

extern ObjectHandlePolicy* DAT_14671e578;

class VMState {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V0a(); virtual void V0b();
    virtual void V0c(); virtual void V0d(); virtual void V0e(); virtual void V0f();
    virtual void V10(); virtual void V11(); virtual void V12();
    virtual void* GetTypeTable();                                    // +0x98
};

struct ScriptType {
    void* unk00;
    void* unk08;
    BSFixedString name;                     // +0x10
};

struct ScriptVariable {
    void* unk00;
    void* unk08;
};

bool FUN_14270e9e0(void* table, SaveStream* stream, void* typeRef);
uint32_t FUN_1426f4290(ScriptType* type);
void FUN_1426f4590(ScriptType* type, BSFixedString* name, uint32_t index);
bool FUN_1426ef6f0(ScriptVariable* variable, SaveStream* stream, VMState* vm);

extern "C" const char DAT_143079878[];
extern "C" const char DAT_1430798d0[];
extern "C" const char DAT_1430798b0[];

class ScriptObject {
public:
    bool FUN_1426ec220(SaveStream* stream, VMState* vm, ErrorLog* log);
    uint8_t PackFlags(const void* bound) const
    {
        uint32_t bits = flags;
        uint8_t saveFlags = 0;
        if (bits & 1)
            saveFlags = 1;
        if (bits & 2)
            saveFlags |= 8;
        if (bits & 4)
            saveFlags |= 2;
        if (bound)
            saveFlags |= 4;
        if (boundFlag & 1)
            saveFlags |= 0x10;
        return saveFlags;
    }

    uint32_t flags;                         // +0x00
    uint32_t unk04;
    ScriptType* type;                       // +0x08
    void* typeRef;                          // +0x10
    union {
        uint64_t boundBits;                 // +0x18: bound data pointer, low bit a flag
        uint8_t boundFlag;
    };
    uint64_t handle;                        // +0x20
    uint64_t unk28;
    ScriptVariable variables[1];            // +0x30
};

struct BoundObject {
    void* unk00;
    uint32_t id80;
};

bool ScriptObject::FUN_1426ec220(SaveStream* stream, VMState* vm, ErrorLog* log)
{
    char buffer[1024];
    uint32_t* bound = (uint32_t*)(boundBits & ~(uint64_t)1);
    bool ok = stream->Write(PackFlags(bound)) && FUN_14270e9e0(vm->GetTypeTable(), stream, &typeRef);
    ok = ok && stream->Write((uint32_t)(flags >> 3));
    if (bound)
        ok = ok && FUN_1404447e0(stream, bound[0x80 / 4]) == 0;
    if (!ok) {
        ContextSlot context(0x12);
        {
            CachedString_FUN_141b41ca0 typeName;
            DAT_14671e578->GetTypeName(handle, &typeName.str);
            FormatTextBuffer(buffer, 0x400, DAT_143079878, FUN_141b41fe0(&type->name), FUN_141b41fe0(&typeName.str));
            ErrorText error(buffer);
            log->PostError(error, 2);
        }
        context.Restore();
    }
    bool result;
    if (flags & 1) {
        uint32_t count = FUN_1426f4290(type);
        result = ok && FUN_1404447e0(stream, count) == 0;
        for (uint32_t i = 0; result && i < count; ++i) {
            result = result && FUN_1426ef6f0(&variables[i], stream, vm);
            if (!result) {
                CachedString_FUN_141b41ca0 typeName;
                DAT_14671e578->GetTypeName(handle, &typeName.str);
                BSFixedString varName(DAT_1430798b0);
                FUN_1426f4590(type, &varName, i);
                FormatTextBuffer(buffer, 0x400, DAT_1430798d0, FUN_141b41fe0(&varName), FUN_141b41fe0(&type->name), FUN_141b41fe0(&typeName.str));
                ErrorText error(buffer);
                log->PostError(error, 2);
            }
        }
    }
    else
        result = ok && stream->Write((uint32_t)0);
    return result;
}
}   // namespace f4m_1426ec220

// @f4 0x1426ec6c0
namespace f4m_1426ec6c0 {
// src: PC_PDB_2019 0x1426ec6c0

// src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    void* pData;
};

namespace BSStorageDefs {
// src: PC_PDB_2019 (enum name)
enum ErrorCode {
    kSuccess = 0
};
}

// src: PC_PDB_2019 (class name)
class BSStorage {
public:
    struct StreamBuffer {
        char pad00[0x10];
        char* pPos;
    };

    virtual ~BSStorage();
    virtual void Vf08();
    virtual void Vf10();
    virtual void Vf18();
    virtual void Vf20();
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiSize, const char* apData);

    template <class T>
    __forceinline BSStorageDefs::ErrorCode Write(T aValue)
    {
        if (UseStreamBuffer && upStreamBuffer) {
            BSStorageDefs::ErrorCode eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult != BSStorageDefs::kSuccess)
                return eResult;
            StreamBuffer* pBuffer = upStreamBuffer;
            *reinterpret_cast<T*>(pBuffer->pPos) = aValue;
            pBuffer->pPos += sizeof(T);
            return BSStorageDefs::kSuccess;
        }
        return Write(sizeof(T), reinterpret_cast<const char*>(&aValue));
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);

public:
    char pad08[8];
    StreamBuffer* upStreamBuffer;   // +0x10
    bool UseStreamBuffer;           // +0x18
};

extern const char DAT_142c4bb83[];
extern BSFixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;
void FUN_142b57d10();

namespace BSScript {
namespace Internal {
// src: PC_PDB_2019 (class name)
class WritableStringTable {
public:
    bool WriteString(BSStorage& arStorage, const BSFixedString& aString) const;
};
}

// src: PC_PDB_2019 (class name)
class IVMSaveLoadInterface {
public:
    virtual ~IVMSaveLoadInterface();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual const Internal::WritableStringTable* GetWritableStringTable() const;
};

// src: PC_PDB_2019 (class name)
class Object {
public:
    static bool SaveEmptyObject(BSStorage& arkStorage, const IVMSaveLoadInterface& akSaveLoadInterface);
};

// src: PC_PDB_2019 0x1426ec6c0
bool Object::SaveEmptyObject(BSStorage& arkStorage, const IVMSaveLoadInterface& akSaveLoadInterface)
{
    bool bResult = false;
    if (arkStorage.Write(false) == BSStorageDefs::kSuccess) {
        if (!(DAT_1458d4178 & 1)) {
            DAT_1458d4178 |= 1;
            new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
            atexit(FUN_142b57d10);
        }
        unsigned int uiZero = 0;
        if (akSaveLoadInterface.GetWritableStringTable()->WriteString(arkStorage, DAT_1458d4170) && arkStorage.Write(uiZero) == BSStorageDefs::kSuccess && arkStorage.Write(uiZero) == BSStorageDefs::kSuccess && arkStorage.Write(uiZero) == BSStorageDefs::kSuccess)
            bResult = true;
    }
    return bResult;
}
}
}   // namespace f4m_1426ec6c0
