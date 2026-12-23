// src/f4staging/f4blk_140520000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x140528520
namespace f4m_140528520 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(nullptr), pBuffer(nullptr), uiAllocSize(0) {}
    void Deallocate();

    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140528520Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The BSTArrayBase constructor, destructor and InitialReserve.  src: f4decomp_symbols.json
void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown140528520Functor& functor, uint32_t count, uint32_t itemSize);

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString members)
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const char* apString);

    const char* pData;
};

// A BSScrapArray<BSFixedString>.  src: PC_PDB_2019 BSScrapArray
class Unknown140528520StringArray {
public:
    explicit Unknown140528520StringArray(uint32_t auiCount)
    {
        FUN_141b10d00(&base);
        base.size = 0;
        Unknown140528520Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        bool reserved = FUN_141b10d50(&base, functor, auiCount, sizeof(BSFixedString));
        functor.vtable = DAT_142c496c8;
        if (reserved) {
            BSFixedString* item = static_cast<BSFixedString*>(allocator.pBuffer);
            for (uint32_t i = 0; i < auiCount; ++i) {
                if (item) {
                    new (item) BSFixedString();
                }
                ++item;
            }
            base.size = auiCount;
        }
    }
    ~Unknown140528520StringArray()
    {
        if (allocator.pBuffer) {
            BSFixedString* item = static_cast<BSFixedString*>(allocator.pBuffer);
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedString();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    BSFixedString& operator[](uint32_t auiIndex) { return static_cast<BSFixedString*>(allocator.pBuffer)[auiIndex]; }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct SCRIPT_PARAMETER;
class ScriptLocals;

// A script.  src: PC_PDB_2019 Script, f4decomp_symbols.json
class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, uint32_t& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool CallGlobalPapyrusFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
    static bool CallPapyrusFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// The console's text log.  src: f4decomp_symbols.json (ConsoleLog::PrintLine)
class ConsoleLog {
public:
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* DAT_1458e0ae0;

// The handle policy of the script virtual machine.  src: PC_PDB_2019 BSScript::IObjectHandlePolicy
class Unknown140528520HandlePolicy {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual uint64_t EmptyHandle();
    virtual uint64_t GetHandleForObject(uint32_t auiType, const void* apObject);
};

// The script virtual machine, an intrusively ref-counted object.  src: PC_PDB_2019 BSScript::IVirtualMachine
class Unknown140528520VirtualMachine {
public:
    virtual ~Unknown140528520VirtualMachine();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual Unknown140528520HandlePolicy& GetObjectHandlePolicy();

    uint32_t uiRefCount;
};

// BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount>.
class Unknown140528520VMPtr {
public:
    Unknown140528520VMPtr(Unknown140528520VirtualMachine* apObject) : pObject(nullptr)
    {
        if (apObject) {
            pObject = apObject;
            _InterlockedIncrement(reinterpret_cast<long*>(&apObject->uiRefCount));
        }
    }
    ~Unknown140528520VMPtr()
    {
        if (pObject && _InterlockedDecrement(reinterpret_cast<long*>(&pObject->uiRefCount)) == 0) {
            delete pObject;
        }
    }

    Unknown140528520VirtualMachine* operator->() const { return pObject; }

    Unknown140528520VirtualMachine* pObject;
};

// The game's script machine holder; its virtual machine at 0xb0.  src: PC_PDB_2019 GameVM
struct Unknown140528520GameVM {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    Unknown140528520VirtualMachine* spVirtualMachine;
};

extern Unknown140528520GameVM* DAT_1458d3308;

// Calls a global papyrus function by its "script.function" name.  src: PC_PDB_2019 0x140533d20
// (`anonymous namespace'::DispatchPapyrusFunction)
bool FUN_140533d20(uint64_t aHandle, const char* const apCurParamString, const Unknown140528520StringArray& arParams, const Script* const apScript, const ScriptLocals* const apScriptLocals);

// src: PC_PDB_2019 0x140528520
bool Script::CallPapyrusFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    char papyrusFunctionAndScriptName[512] = "";
    char papyrusArgs[10][512] = { "", "", "", "", "", "", "", "", "", "" };
    bool result = false;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, papyrusFunctionAndScriptName,
            papyrusArgs[0], papyrusArgs[1], papyrusArgs[2], papyrusArgs[3], papyrusArgs[4], papyrusArgs[5], papyrusArgs[6], papyrusArgs[7], papyrusArgs[8], papyrusArgs[9])) {
        if (apRefObject && papyrusFunctionAndScriptName[0] != '\0') {
            Unknown140528520StringArray kparams(10);
            for (uint32_t i = 0; i < 10; ++i) {
                kparams[i] = papyrusArgs[i];
            }
            Unknown140528520VMPtr spvm(DAT_1458d3308->spVirtualMachine);
            result = FUN_140533d20(spvm->GetObjectHandlePolicy().GetHandleForObject(apRefObject->cFormType, apRefObject), papyrusFunctionAndScriptName, kparams, apScript, apScriptLocals);
        } else {
            DAT_1458e0ae0->PrintLine("No reference selected or no function given");
        }
    }
    return result;
}
}   // namespace f4m_140528520

// @f4 0x1405288f0
namespace f4m_1405288f0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(nullptr), pBuffer(nullptr), uiAllocSize(0) {}
    void Deallocate();

    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1405288f0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The BSTArrayBase constructor, destructor and InitialReserve.  src: f4decomp_symbols.json
void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown1405288f0Functor& functor, uint32_t count, uint32_t itemSize);

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString members)
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const char* apString);

    const char* pData;
};

// A BSScrapArray<BSFixedString>.  src: PC_PDB_2019 BSScrapArray
class Unknown1405288f0StringArray {
public:
    explicit Unknown1405288f0StringArray(uint32_t auiCount)
    {
        FUN_141b10d00(&base);
        base.size = 0;
        Unknown1405288f0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        bool reserved = FUN_141b10d50(&base, functor, auiCount, sizeof(BSFixedString));
        functor.vtable = DAT_142c496c8;
        if (reserved) {
            BSFixedString* item = static_cast<BSFixedString*>(allocator.pBuffer);
            for (uint32_t i = 0; i < auiCount; ++i) {
                if (item) {
                    new (item) BSFixedString();
                }
                ++item;
            }
            base.size = auiCount;
        }
    }
    ~Unknown1405288f0StringArray()
    {
        if (allocator.pBuffer) {
            BSFixedString* item = static_cast<BSFixedString*>(allocator.pBuffer);
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedString();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    BSFixedString& operator[](uint32_t auiIndex) { return static_cast<BSFixedString*>(allocator.pBuffer)[auiIndex]; }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;

// A script.  src: PC_PDB_2019 Script, f4decomp_symbols.json
class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, uint32_t& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool CallQuestPapyrusFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// The console's text log.  src: f4decomp_symbols.json (ConsoleLog::PrintLine)
class ConsoleLog {
public:
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* DAT_1458e0ae0;

// The handle policy of the script virtual machine.  src: PC_PDB_2019 BSScript::IObjectHandlePolicy
class Unknown1405288f0HandlePolicy {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual uint64_t EmptyHandle();
    virtual uint64_t GetHandleForObject(uint32_t auiType, const void* apObject);
};

// The script virtual machine, an intrusively ref-counted object.  src: PC_PDB_2019 BSScript::IVirtualMachine
class Unknown1405288f0VirtualMachine {
public:
    virtual ~Unknown1405288f0VirtualMachine();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual Unknown1405288f0HandlePolicy& GetObjectHandlePolicy();

    uint32_t uiRefCount;
};

// BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount>.
class Unknown1405288f0VMPtr {
public:
    Unknown1405288f0VMPtr(Unknown1405288f0VirtualMachine* apObject) : pObject(nullptr)
    {
        if (apObject) {
            pObject = apObject;
            _InterlockedIncrement(reinterpret_cast<long*>(&apObject->uiRefCount));
        }
    }
    ~Unknown1405288f0VMPtr()
    {
        if (pObject && _InterlockedDecrement(reinterpret_cast<long*>(&pObject->uiRefCount)) == 0) {
            delete pObject;
        }
    }

    Unknown1405288f0VirtualMachine* operator->() const { return pObject; }

    Unknown1405288f0VirtualMachine* pObject;
};

// The game's script machine holder; its virtual machine at 0xb0.  src: PC_PDB_2019 GameVM
struct Unknown1405288f0GameVM {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    Unknown1405288f0VirtualMachine* spVirtualMachine;
};

extern Unknown1405288f0GameVM* DAT_1458d3308;

// Calls a global papyrus function by its "script.function" name.  src: PC_PDB_2019 0x140533d20
// (`anonymous namespace'::DispatchPapyrusFunction)
bool FUN_140533d20(uint64_t aHandle, const char* const apCurParamString, const Unknown1405288f0StringArray& arParams, const Script* const apScript, const ScriptLocals* const apScriptLocals);

// A quest form; its form type byte at 0x1a.  src: PC_PDB_2019 TESForm
class Unknown1405288f0Quest {
public:
    virtual ~Unknown1405288f0Quest();

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// src: PC_PDB_2019 0x1405288f0
bool Script::CallQuestPapyrusFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    Unknown1405288f0Quest* pquest = nullptr;
    char papyrusFunctionAndScriptName[512] = "";
    char papyrusArgs[10][512] = { "", "", "", "", "", "", "", "", "", "" };
    bool result = false;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pquest, papyrusFunctionAndScriptName,
            papyrusArgs[0], papyrusArgs[1], papyrusArgs[2], papyrusArgs[3], papyrusArgs[4], papyrusArgs[5], papyrusArgs[6], papyrusArgs[7], papyrusArgs[8], papyrusArgs[9])) {
        if (pquest && papyrusFunctionAndScriptName[0] != '\0') {
            Unknown1405288f0StringArray kparams(10);
            for (uint32_t i = 0; i < 10; ++i) {
                kparams[i] = papyrusArgs[i];
            }
            Unknown1405288f0VMPtr spvm(DAT_1458d3308->spVirtualMachine);
            result = FUN_140533d20(spvm->GetObjectHandlePolicy().GetHandleForObject(pquest->formType, pquest), papyrusFunctionAndScriptName, kparams, apScript, apScriptLocals);
        } else {
            DAT_1458e0ae0->PrintLine("No quest or function given");
        }
    }
    return result;
}
}   // namespace f4m_1405288f0

// @f4 0x140528cd0
namespace f4m_140528cd0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(nullptr), pBuffer(nullptr), uiAllocSize(0) {}
    void Deallocate();

    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140528cd0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The BSTArrayBase constructor, destructor and InitialReserve.  src: f4decomp_symbols.json
void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown140528cd0Functor& functor, uint32_t count, uint32_t itemSize);

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString members)
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const char* apString);

    const char* pData;
};

// A BSScrapArray<BSFixedString>.  src: PC_PDB_2019 BSScrapArray
class Unknown140528cd0StringArray {
public:
    explicit Unknown140528cd0StringArray(uint32_t auiCount)
    {
        FUN_141b10d00(&base);
        base.size = 0;
        Unknown140528cd0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        bool reserved = FUN_141b10d50(&base, functor, auiCount, sizeof(BSFixedString));
        functor.vtable = DAT_142c496c8;
        if (reserved) {
            BSFixedString* item = static_cast<BSFixedString*>(allocator.pBuffer);
            for (uint32_t i = 0; i < auiCount; ++i) {
                if (item) {
                    new (item) BSFixedString();
                }
                ++item;
            }
            base.size = auiCount;
        }
    }
    ~Unknown140528cd0StringArray()
    {
        if (allocator.pBuffer) {
            BSFixedString* item = static_cast<BSFixedString*>(allocator.pBuffer);
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedString();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    BSFixedString& operator[](uint32_t auiIndex) { return static_cast<BSFixedString*>(allocator.pBuffer)[auiIndex]; }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;

// A script.  src: PC_PDB_2019 Script, f4decomp_symbols.json
class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, uint32_t& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool CallGlobalPapyrusFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// The console's text log.  src: f4decomp_symbols.json (ConsoleLog::PrintLine)
class ConsoleLog {
public:
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* DAT_1458e0ae0;

// The handle policy of the script virtual machine.  src: PC_PDB_2019 BSScript::IObjectHandlePolicy
class Unknown140528cd0HandlePolicy {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual uint64_t EmptyHandle();
};

// The script virtual machine, an intrusively ref-counted object.  src: PC_PDB_2019 BSScript::IVirtualMachine
class Unknown140528cd0VirtualMachine {
public:
    virtual ~Unknown140528cd0VirtualMachine();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual Unknown140528cd0HandlePolicy& GetObjectHandlePolicy();

    uint32_t uiRefCount;
};

// BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount>.
class Unknown140528cd0VMPtr {
public:
    Unknown140528cd0VMPtr(Unknown140528cd0VirtualMachine* apObject) : pObject(nullptr)
    {
        if (apObject) {
            pObject = apObject;
            _InterlockedIncrement(reinterpret_cast<long*>(&apObject->uiRefCount));
        }
    }
    ~Unknown140528cd0VMPtr()
    {
        if (pObject && _InterlockedDecrement(reinterpret_cast<long*>(&pObject->uiRefCount)) == 0) {
            delete pObject;
        }
    }

    Unknown140528cd0VirtualMachine* operator->() const { return pObject; }

    Unknown140528cd0VirtualMachine* pObject;
};

// The game's script machine holder; its virtual machine at 0xb0.  src: PC_PDB_2019 GameVM
struct Unknown140528cd0GameVM {
    uint64_t unk00[22];
    Unknown140528cd0VirtualMachine* spVirtualMachine;
};

extern Unknown140528cd0GameVM* DAT_1458d3308;

// Calls a global papyrus function by its "script.function" name.  src: PC_PDB_2019 0x140533d20
// (`anonymous namespace'::DispatchPapyrusFunction)
bool FUN_140533d20(uint64_t aHandle, const char* const apCurParamString, const Unknown140528cd0StringArray& arParams, const Script* const apScript, const ScriptLocals* const apScriptLocals);

// src: PC_PDB_2019 0x140528cd0
bool Script::CallGlobalPapyrusFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    char papyrusFunctionAndScriptName[512] = "";
    char papyrusArgs[10][512] = { "", "", "", "", "", "", "", "", "", "" };
    bool result = false;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, papyrusFunctionAndScriptName,
            papyrusArgs[0], papyrusArgs[1], papyrusArgs[2], papyrusArgs[3], papyrusArgs[4], papyrusArgs[5], papyrusArgs[6], papyrusArgs[7], papyrusArgs[8], papyrusArgs[9])) {
        if (papyrusFunctionAndScriptName[0] != '\0') {
            Unknown140528cd0StringArray kparams(10);
            for (uint32_t i = 0; i < 10; ++i) {
                kparams[i] = papyrusArgs[i];
            }
            Unknown140528cd0VMPtr spvm(DAT_1458d3308->spVirtualMachine);
            result = FUN_140533d20(spvm->GetObjectHandlePolicy().EmptyHandle(), papyrusFunctionAndScriptName, kparams, apScript, apScriptLocals);
        } else {
            DAT_1458e0ae0->PrintLine("No function given");
        }
    }
    return result;
}
}   // namespace f4m_140528cd0
