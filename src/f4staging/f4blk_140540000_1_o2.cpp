// src/f4staging/f4blk_140540000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x140541080
namespace f4m_140541080 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, uint32_t*) throw();

class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* text;
};

struct Entry_140541080
{
    BSFixedString key;          // 0x00
    void* value;                // 0x08
};

typedef void (*Callback_140541080)(Entry_140541080* a, Entry_140541080* b);

struct Table_140541080
{
    uint32_t pad00;
    uint32_t count;             // 0x04
    uint32_t size;              // 0x08
    uint32_t freeCount;         // 0x0c
    char pad10[0x10];
    Entry_140541080* entries;   // 0x20

    void FUN_140541080(Callback_140541080 callback, bool freeMemory);
};

void Table_140541080::FUN_140541080(Callback_140541080 callback, bool freeMemory)
{
    Entry_140541080* entry = entries;
    if (entry)
    {
        uint32_t remaining = count;
        while (remaining)
        {
            --remaining;
            if (entry->value)
            {
                callback(entry, entry);
                entry->value = 0;
                entry->key.~BSFixedString();
            }
            ++entry;
        }
        if (freeMemory)
        {
            Entry_140541080* memory = entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(memory, false);
            count = 0;
            entries = 0;
        }
    }
    else
    {
        count = 0;
    }
    size = count;
    freeCount = count;
}
}   // namespace f4m_140541080

// @f4 0x140541140
namespace f4m_140541140 {
// A Gamebryo byte stream.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    // src: reasoned (stream slots 1-4)
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual uint32_t GetPosition() const;
    virtual void GetBufferInfo(void* info);
    // src: reasoned (reads or writes raw bytes and returns the count)
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t Read(void* buffer, uint64_t bytes)
    {
        uint64_t read = DoRead(buffer, bytes);
        absolutePosition += read;
        return read;
    }

    uint64_t Write(const void* buffer, uint64_t bytes)
    {
        uint64_t written = DoWrite(buffer, bytes);
        absolutePosition += written;
        return written;
    }

    uint64_t absolutePosition;
};

// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Writes count values as raw bytes.  src: modding community (Buffout 4 PDB)
template <>
void NiBinaryStreamSave<uint32_t>(NiBinaryStream& stream, uint32_t* values, uint32_t count)
{
    uint32_t elementSize = sizeof(uint32_t);
    stream.Write(values, count * elementSize);
}
}   // namespace f4m_140541140

// @f4 0x140541170
namespace f4m_140541170 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual uint64_t unknown030(void* context, int count);
    uint64_t total;
};

struct Object
{
    uint8_t unknown000[0x3a0];
    VirtualObject* unknown3a0;
};

void FUN_140541170(Object* object, void* context)
{
    VirtualObject* vo = object->unknown3a0;
    uint64_t value = vo->unknown030(context, 4);
    vo->total += value;
}
}   // namespace f4m_140541170

// @f4 0x1405411a0
namespace f4m_1405411a0 {
class Script;
class ScriptLocals;
class BGSBaseAlias;

class BSFixedString
{
public:
    const char* QString() const;

    const char* pData;
};

namespace BSScript
{
class ObjectTypeInfo;
class Variable;

class IObjectHandlePolicy
{
public:
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(uint32_t auiType, uint64_t auiHandle) const;
    virtual bool GetHandleType(uint64_t auiHandle, uint32_t& auiType) const;
    virtual bool IsHandleObjectAvailable(uint64_t auiHandle) const;
    virtual bool IsHandleLoaded(uint64_t auiHandle) const;
    virtual uint64_t EmptyHandle() const;
    virtual uint64_t GetInvalidHandle() const;
    virtual uint64_t GetHandleForObject(uint32_t auiType, const void* apObject) const;
};

class IFunction
{
public:
    virtual ~IFunction();
    virtual const BSFixedString& GetName() const;
};

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    IObjectHandlePolicy& GetObjectHandlePolicy()
    {
        return GetObjectHandlePolicyImpl();
    }

private:
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual IObjectHandlePolicy& GetObjectHandlePolicyImpl();
};
}

template <class T> class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

namespace GameScript
{
// CreateVarFromValue
bool FUN_14135baf0(uint64_t auiHandle, const BSTSmartPointer<BSScript::ObjectTypeInfo>& aspType,
                        BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar);
}

bool FUN_1405335a0(const char* apString, const Script* apScript, const ScriptLocals* apScriptLocals,
                   BGSBaseAlias*& arpAlias);   // CalculateAliasFromString

class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* DAT_1458e0ae0;

class FixedLengthMemoryManagementPol
{
public:
    char cBuffer[256];
};

class BSStringFixed256 : public FixedLengthMemoryManagementPol
{
public:
    BSStringFixed256() : pString(0), usLen(0), usMax(0) {}
    int FUN_14042e5f0(const char* apFormat, ...);   // SPrintF
    const char* c_str() const { return pString ? pString : ""; }

    char* pString;
    uint16_t usLen;
    uint16_t usMax;
};

// The error lambda of the Papyrus parameter conversion.
struct ParameterConversionError
{
    void operator()(const char* apError) const
    {
        const char* pFunctionName = (*pspFunction)->GetName().QString();
        DAT_1458e0ae0->PrintLine("Function %s parameter %u failed conversion - %s", pFunctionName, *puiParameter + 1,
                                 apError);
    }

    const BSTSmartPointer<BSScript::IFunction>* pspFunction;
    const uint32_t* puiParameter;
};

// src: PC_PDB_2019 0x1405411a0
bool FUN_1405411a0(const char* const apString, const Script* const apScript, const ScriptLocals* const apScriptLocals,
                   const BSTSmartPointer<BSScript::ObjectTypeInfo>& aspTargetType, BSScript::IVirtualMachine& arVM,
                   BSScript::Variable& arVar, const ParameterConversionError& aErrorFunctor)
{
    BGSBaseAlias* palias = 0;
    if (FUN_1405335a0(apString, apScript, apScriptLocals, palias))
    {
        bool bResult = GameScript::FUN_14135baf0(arVM.GetObjectHandlePolicy().GetHandleForObject(0xa0, palias),
                                                      aspTargetType, arVM, arVar);
        if (!bResult)
        {
            BSStringFixed256 errorBuffer;
            errorBuffer.FUN_14042e5f0("%s is not the right type", apString);
            aErrorFunctor(errorBuffer.c_str());
        }
        return bResult;
    }
    else
    {
        BSStringFixed256 errorBuffer;
        errorBuffer.FUN_14042e5f0("%s is not a known alias", apString);
        aErrorFunctor(errorBuffer.c_str());
        return false;
    }
}
}   // namespace f4m_1405411a0

// @f4 0x140541520
namespace f4m_140541520 {
struct Script;
struct ScriptLocals;
struct TESForm;
struct Variable;
struct BSFixedString;

// Smart pointer to the target object type; only its address is forwarded.
struct ObjectTypeInfoPtr
{
    void* pPtr;
};

// Fixed-size formatting buffer: the resulting short string descriptor sits
// just past the inline character storage.
struct FixedStringBuffer256
{
    char text[256];
    const char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

// Object handle policy returned by the script virtual machine.
class ObjectHandlePolicy // src: reasoned
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual unsigned __int64 GetHandleForObject(int, TESForm*) = 0;
};

// Script virtual machine; the handle policy accessor is a late virtual slot.
class VirtualMachine // src: reasoned
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual ObjectHandlePolicy* GetObjectHandlePolicy() = 0;
};

// Function info object reached through the error functor's smart pointer.
class ScriptFunctionInfo // src: reasoned
{
public:
    virtual void Unk00() = 0;
    virtual const BSFixedString* GetName() const = 0;
};

// Error functor: a function object plus the index of the failing parameter.
struct ErrorFunctor
{
    ScriptFunctionInfo** function;
    unsigned int* curParam;
};

extern "C" bool FUN_140533420(const char*, const Script*, const ScriptLocals*, TESForm**);
extern "C" bool FUN_14135baf0(unsigned __int64, const ObjectTypeInfoPtr&, VirtualMachine&, Variable&);
extern "C" int FUN_14042e5f0(FixedStringBuffer256*, const char*, ...);
extern "C" const char* FUN_141b41fe0(const BSFixedString*);
extern "C" void FUN_141262e90(void*, const char*, ...);

extern const char DAT_142c4bb83[];
extern const char DAT_142c9c408[];
extern const char DAT_142ca2240[];
extern const char DAT_142ca2260[];
extern void* DAT_1458e0ae0;

bool FUN_140541520(const char* apString, const Script* apScript, const ScriptLocals* apScriptLocals,
                   const ObjectTypeInfoPtr& aspTargetType, VirtualMachine& arVM, Variable& arVar,
                   const ErrorFunctor& aErrorFunctor) // src: PC_PDB_2019 0x140541520
{
    TESForm* pform = nullptr;
    FixedStringBuffer256 errorBuffer;
    if (FUN_140533420(apString, apScript, apScriptLocals, &pform))
    {
        ObjectHandlePolicy* policy = arVM.GetObjectHandlePolicy();
        unsigned __int64 handle = policy->GetHandleForObject(0, pform);
        bool converted = FUN_14135baf0(handle, aspTargetType, arVM, arVar);
        if (!converted)
        {
            errorBuffer.pString = nullptr;
            errorBuffer.sLen = 0;
            errorBuffer.sMaxLen = 0;
            FUN_14042e5f0(&errorBuffer, DAT_142ca2240, apString);

            const char* message = DAT_142c4bb83;
            if (errorBuffer.pString != nullptr)
                message = errorBuffer.pString;

            const char* functionName = FUN_141b41fe0((*aErrorFunctor.function)->GetName());
            FUN_141262e90(DAT_1458e0ae0, DAT_142c9c408, functionName,
                          *aErrorFunctor.curParam + 1, message);
        }
        return converted;
    }

    errorBuffer.pString = nullptr;
    errorBuffer.sLen = 0;
    errorBuffer.sMaxLen = 0;
    FUN_14042e5f0(&errorBuffer, DAT_142ca2260, apString);

    const char* message = DAT_142c4bb83;
    if (errorBuffer.pString != nullptr)
        message = errorBuffer.pString;

    const char* functionName = FUN_141b41fe0((*aErrorFunctor.function)->GetName());
    FUN_141262e90(DAT_1458e0ae0, DAT_142c9c408, functionName,
                  *aErrorFunctor.curParam + 1, message);
    return false;
}
}   // namespace f4m_140541520
