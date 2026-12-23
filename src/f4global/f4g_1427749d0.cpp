// src: PC_PDB_2019 0x1427749d0
#include "f4_common.h"
#include <string.h>

extern const void* const DAT_1430811b8[];
extern const void* const DAT_143081548[];
extern const void* const DAT_143081588[];
extern const void* const DAT_1430815c8[];
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

class BSBitReader;
class ScrapHeap;
struct BSFixedString { void* pData; };
void FUN_141b41ca0(BSFixedString*);
void FUN_141b41e60(BSFixedString*);
ScrapHeap* FUN_141b0e470(char*);
void FUN_141b0f450(char*, uint32_t*);
void* FUN_141b13f70(ScrapHeap*, uint64_t, uint64_t);

inline ScrapHeap* GetThreadScrapHeap()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0e470(DAT_1438cc980);
}

#pragma pack(push, 4)
struct Argument {
    enum Type { kNone = 0, kIdentifier = 1, kString = 2, kInt = 3, kLiteral8 = 8 };
    Argument() : eType(kNone) { data.i = 0; memset(&data, 0, sizeof(data)); }
    ~Argument() { Release(); }
    void Release()
    {
        if (eType == kIdentifier || eType == kString || eType == kLiteral8)
            FUN_141b41e60(reinterpret_cast<BSFixedString*>(&data));
    }
    Type eType;
    union { int i; void* p; } data;
};
#pragma pack(pop)

struct TypeInfo {
    enum RawType { kNone = 0, kObject = 1, kString = 2, kInt = 3 };
    TypeInfo() { data.raw = 0; }
    TypeInfo(RawType aeType) { data.raw = 0; data.eRawType = aeType; }
    bool operator==(const TypeInfo& arOther) const { return data.raw == arOther.data.raw; }
    bool operator!=(const TypeInfo& arOther) const { return data.raw != arOther.data.raw; }
    union { uint64_t raw; RawType eRawType; } data;
};

struct Variable {
    Variable() { value.p = 0; varType.data.eRawType = TypeInfo::kNone; }
    ~Variable();
    TypeInfo varType;
    union { void* p; } value;
};
void FUN_1426f0960(Variable*);
inline Variable::~Variable() { FUN_1426f0960(this); }

struct ICachedErrorMessage { const void* const* pVTable; };
void FUN_14270a120(ICachedErrorMessage*);
void FUN_14270a140(ICachedErrorMessage*);
class ErrorLogger;
void FUN_14270a8f0(ErrorLogger*, const ICachedErrorMessage&, int);

namespace BSScript {
namespace Internal {
class CodeTasklet;
}
}
using BSScript::Internal::CodeTasklet;
struct NotIntMessageFn { CodeTasklet* pThis; };
struct NotIntMessage : ICachedErrorMessage {
    explicit NotIntMessage(const NotIntMessageFn& arFn)
    {
        FUN_14270a120(this);
        pVTable = DAT_1430811b8;
        pFn = &arFn;
        FUN_141b41ca0(&sCached);
    }
    ~NotIntMessage()
    {
        FUN_141b41e60(&sCached);
        FUN_14270a140(this);
    }
    const NotIntMessageFn* pFn;
    BSFixedString sCached;
};

class ErrorLogger {
public:
    void PostError(const NotIntMessageFn& arFn, int aeSeverity) { FUN_14270a8f0(this, NotIntMessage(arFn), aeSeverity); }
};

struct FuncImpl {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void DeleteThis(bool abDeallocate);
};

struct ScrapFunction {
    ~ScrapFunction()
    {
        if (pImpl) {
            pImpl->DeleteThis(pImpl != reinterpret_cast<FuncImpl*>(this));
            pImpl = 0;
        }
    }
    void* space[3];
    FuncImpl* pImpl;
};

struct LocalFunction : ScrapFunction {
    explicit LocalFunction(const void* const* apVTable)
    {
        space[0] = const_cast<void*>(static_cast<const void*>(apVTable));
        pImpl = reinterpret_cast<FuncImpl*>(this);
    }
};

struct GetElementFn {
    Variable* pIndex;
    CodeTasklet* pThis;
};

inline void* operator new(size_t, void* apWhere) { return apWhere; }
inline void operator delete(void*, void*) {}

struct FuncImplBase {
    explicit FuncImplBase(const void* const* apVTable) : pVTable(apVTable) {}
    const void* const* pVTable;
};
struct GetElementCallable {
    explicit GetElementCallable(const GetElementFn& arFn) : fn(arFn) {}
    GetElementFn fn;
};
struct GetElementImpl : FuncImplBase {
    explicit GetElementImpl(const GetElementFn& arFn) : FuncImplBase(DAT_143081548), callee(arFn) {}
    GetElementCallable callee;
    void* pad;
};

struct GetElementFunction {
    explicit GetElementFunction(GetElementFn aFn)
    {
        GetElementImpl* p = new (FUN_141b13f70(GetThreadScrapHeap(), sizeof(GetElementImpl), 8)) GetElementImpl(aFn);
        pImpl = reinterpret_cast<FuncImpl*>(p);
    }
    ~GetElementFunction()
    {
        if (pImpl)
            pImpl->DeleteThis(pImpl != reinterpret_cast<FuncImpl*>(this));
    }
    void* space[3];
    FuncImpl* pImpl;
};

namespace BSScript {
namespace Internal {
class CodeTasklet {
public:
    char pad0[0x20];
    ErrorLogger* rkErrorLogger;
    char pad28[0x3d - 0x28];
    uint8_t ubLocalVarBitCount;
    uint8_t ubMemberVarBitCount;

private:
    void HandleArraySetElement(BSBitReader& arArgStream);
};
}
}

bool FUN_142777850(CodeTasklet*, const Argument&, const Variable&, bool, const GetElementFunction&, const ScrapFunction&, const ScrapFunction&);
bool FUN_142778d10(CodeTasklet*, const Argument&, Variable&);
bool FUN_142789120(Argument&, BSBitReader&, uint32_t, uint32_t);

// Reads the three operands, converts index and source, then stores the source into the array element.
__forceinline void SetArrayElement(CodeTasklet* self, BSBitReader& arArgStream, Argument& sourceArg, Argument& destIndexArg, Argument& destArrayArg)
{
    bool bvalid = true;
    bvalid = FUN_142789120(destArrayArg, arArgStream, self->ubLocalVarBitCount, self->ubMemberVarBitCount) && bvalid;
    bvalid = FUN_142789120(destIndexArg, arArgStream, self->ubLocalVarBitCount, self->ubMemberVarBitCount) && bvalid;
    bvalid = FUN_142789120(sourceArg, arArgStream, self->ubLocalVarBitCount, self->ubMemberVarBitCount) && bvalid;
    Variable destIndexVar;
    Variable sourceVar;
    if (bvalid && FUN_142778d10(self, destIndexArg, destIndexVar) && FUN_142778d10(self, sourceArg, sourceVar)) {
        if (TypeInfo(TypeInfo::kInt) != destIndexVar.varType) {
            NotIntMessageFn fn = { self };
            self->rkErrorLogger->PostError(fn, 2);
        } else {
            GetElementFn fnGet = { &destIndexVar, self };
            bvalid = bvalid && FUN_142777850(self, destArrayArg, sourceVar, false, GetElementFunction(fnGet),
                                           LocalFunction(DAT_143081588), LocalFunction(DAT_1430815c8));
        }
    }
}

void BSScript::Internal::CodeTasklet::HandleArraySetElement(BSBitReader& arArgStream)
{
    SetArrayElement(this, arArgStream, Argument(), Argument(), Argument());
}
