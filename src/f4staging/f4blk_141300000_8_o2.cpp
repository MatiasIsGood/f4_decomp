// src/f4staging/f4blk_141300000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <utility>

// @f4 0x141308d90
namespace f4m_141308d90 {
extern "C" {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
void __fastcall FUN_140551440(void* arr, uint32_t newSize);
void __fastcall FUN_1426f0960(void* var);
void __fastcall FUN_141309c90(void* var, const void* a1, const void* a2);
uint32_t __fastcall FUN_1404de1a0(const void* var);
}

struct MemCtx_141308d90 {
    uint32_t saved;
    MemCtx_141308d90(uint32_t ctx) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = ctx; }
    ~MemCtx_141308d90() { DAT_146a8c9c0 = saved; }
};

struct TypeInfo_141308d90 {
    uint64_t raw;
    TypeInfo_141308d90() {}
    TypeInfo_141308d90(uint32_t ty) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = ty; }
};

struct Variable_141308d90 {
    TypeInfo_141308d90 type;
    uint64_t value;
    Variable_141308d90() {}
    Variable_141308d90(TypeInfo_141308d90 ty) : type(ty), value(0) {}
    ~Variable_141308d90() { FUN_1426f0960(this); }
    void Swap(Variable_141308d90& other) {
        TypeInfo_141308d90 ty = type;
        type = other.type;
        other.type = ty;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
};

struct VarArray_141308d90 {
    uint64_t pad;
    Variable_141308d90* data;
};

struct Src_141308d90 {
    const void* p0;
    bool b8;
    uint8_t pad[7];
    const void* p10;
};

// Packs native struct fields into a Papyrus variable array under script memory context.
// src: PC_PDB_2019 0x141308d90
bool PackStruct_141308d90(const Src_141308d90& src, VarArray_141308d90& outArr) {
    MemCtx_141308d90 ctx(0x12);
    FUN_140551440(&outArr, 2);
    {
        Variable_141308d90 tmp;
        FUN_141309c90(&tmp, src.p0, src.p10);
        tmp.Swap(outArr.data[0]);
    }
    {
        bool b1 = src.b8;
        Variable_141308d90 tmp(TypeInfo_141308d90(5));
        if (FUN_1404de1a0(&tmp) == 5) {
            tmp.value = b1 ? 1ull : 0ull;
        }
        tmp.Swap(outArr.data[1]);
    }
    return true;
}
}   // namespace f4m_141308d90

// @f4 0x141308ed0
namespace f4m_141308ed0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_141308ed0
{
    explicit ScopedMemoryContext_141308ed0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141308ed0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class TESObjectREFR;
class ScrapHeap;

namespace BSScript
{
    class TypeInfo
    {
    public:
        uint64_t uiRawType;
    };

    class Variable
    {
    public:
        ~Variable() throw() { Cleanup(); }
        Variable& operator=(Variable&& aRhs) throw()
        {
            std::swap(aRhs.VarType, VarType);
            std::swap(aRhs.uValue.p, uValue.p);
            return *this;
        }
        TypeInfo VarType;       // 0x00
        union
        {
            int64_t i;
            void* p;
        } uValue;               // 0x08

    private:
        void Cleanup() throw();
    };
}

class BSScrapArrayAllocator
{
public:
    ScrapHeap* pAllocator;      // 0x00
    void* pData;                // 0x08
    uint32_t uiCapacity;        // 0x10
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t auiSize) throw();
    T& operator[](uint32_t aIndex) { return static_cast<T*>(this->pData)[aIndex]; }
};

BSScript::Variable FUN_141309c90(void* apVM, TESObjectREFR* apRef) throw();

struct Holder_141308ed0 { char pad[8]; void* pVM; };
struct Event_141308ed0 { char pad[0x60]; TESObjectREFR* pRef; };

// Lambda in BGSGameScriptFragmentEventHandler.cpp; captures by reference.
struct Lambda_141308ed0
{
    Holder_141308ed0& rHolder;
    Event_141308ed0& rEvent;

    bool FUN_141308ed0(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) throw();
};

// src: PC_PDB_2019 0x141308ed0 (<lambda>::operator())
bool Lambda_141308ed0::FUN_141308ed0(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) throw()
{
    ScopedMemoryContext_141308ed0 scope(0x12);
    arArgs.SetSize(1);
    BSScript::Variable var = FUN_141309c90(rHolder.pVM, rEvent.pRef);
    arArgs[0] = std::move(var);
    return true;
}
}   // namespace f4m_141308ed0

// @f4 0x141308fb0
namespace f4m_141308fb0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // the thread's memory context

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

namespace BSScript {

// src: PC_PDB_2019 (BSScript::TypeInfo, reduced)
class TypeInfo
{
public:
    enum RawType
    {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    TypeInfo() : uiRawType(0) {}
    TypeInfo(RawType aeType) { uiRawType = 0; eRawType = aeType; }

    RawType GetRawType() const throw();

    union
    {
        RawType eRawType;
        unsigned __int64 uiRawType;
    };
};

// src: PC_PDB_2019 (BSScript::Variable, 16 bytes; its destructor releases the value)
class Variable
{
public:
    Variable() : uiValue(0) {}
    explicit Variable(const TypeInfo& arType) : VarType(arType), uiValue(0) {}
    ~Variable() { Cleanup(); }

    void SetUInt(unsigned int auiValue)
    {
        if (VarType.GetRawType() == TypeInfo::kInt)
            uiValue = auiValue;
    }

    Variable& operator=(Variable&& arRHS)
    {
        TypeInfo type = arRHS.VarType;
        arRHS.VarType = VarType;
        VarType = type;
        unsigned __int64 value = arRHS.uiValue;
        arRHS.uiValue = uiValue;
        uiValue = value;
        return *this;
    }

    TypeInfo VarType;           // 00
    unsigned __int64 uiValue;   // 08

private:
    void Cleanup() throw();
};

}   // namespace BSScript

// src: PC_PDB_2019 (BSScrapArrayAllocator)
class BSScrapArrayAllocator
{
public:
    void* pScrapHeap;          // 00
    void* pData;               // 08
    unsigned int uiCapacity;   // 10
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>, reduced)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize) throw();
    T& operator[](unsigned int auiIndex) { return ((T*)this->pData)[auiIndex]; }
};

// src: PC_PDB_2019 (BSScrapArray<T>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// The script event whose 16-bit value is sent as the fragment's single int argument (reduced).
struct ScriptFragmentEventData
{
    char unk00[0x14];
    unsigned short usValue;   // 14
};

// Packs the event's value as the script call's single int argument (BGSGameScriptFragmentEventHandler.cpp).
struct ScriptFragmentIntArgument_141308fb0
{
    bool operator()(BSScrapArray<BSScript::Variable>& arArgs) const;

    const ScriptFragmentEventData* pEvent;   // 00
};

// src: reasoned (address 0x141308fb0)
bool ScriptFragmentIntArgument_141308fb0::operator()(BSScrapArray<BSScript::Variable>& arArgs) const
{
    MemoryContextScope scope(0x12);
    arArgs.SetSize(1);
    unsigned int uiValue = pEvent->usValue;
    BSScript::TypeInfo kType(BSScript::TypeInfo::kInt);
    BSScript::Variable kArg(kType);
    kArg.SetUInt(uiValue);
    arArgs[0] = static_cast<BSScript::Variable&&>(kArg);
    return true;
}
}   // namespace f4m_141308fb0
