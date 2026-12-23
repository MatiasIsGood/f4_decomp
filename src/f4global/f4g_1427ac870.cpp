#include "f4_common.h"

class BSFixedString {
public:
    const char* data;
    BSFixedString(const BSFixedString& other);
};
namespace BSScript {
struct TypeInfo { uint64_t raw; };
namespace ByteCode {
class PackedInstructionStream {
public:
    void* body[2];
    PackedInstructionStream();
    void Adopt(PackedInstructionStream& other);
};
}
namespace Internal {
class VDescTable {
public:
    void* body[2];
    VDescTable();
    void Adopt(VDescTable& other);
};
}
}
class MemoryManager {
public:
    void* Allocate(size_t size, unsigned alignment, bool aligned);
    friend void* operator new[](size_t size);
protected:
    static void UpdateInitState(char* name, unsigned* fence);
};
extern MemoryManager DAT_1438cc980;  // cbuffer
extern unsigned DAT_1438cce00;       // DAT_1438cce00
template <class T> struct BSScrapArray {
    void* allocator;
    T* data;
    unsigned capacity;
    unsigned pad_;
    unsigned count;
};

namespace BSScript {
struct RefCountField {
    unsigned refCount;
    RefCountField() : refCount(0) {}
};
class IFunction {
public:
    virtual unsigned GetRefCount();
    RefCountField refs;
    unsigned pad_;
    enum FunctionType { kNormal };
};
namespace Internal {
class ScriptFunction : IFunction {
public:
    struct CreationParameters {
        BSFixedString sName;
        BSFixedString sObjName;
        BSFixedString sStateName;
        TypeInfo kRetType;
        VDescTable kDescTable;
        bool bStatic;
        IFunction::FunctionType eFunctionType;
        unsigned uiUserFlags;
        BSFixedString sDocString;
        ByteCode::PackedInstructionStream kInstructions;
        BSFixedString sSourceFilename;
        BSScrapArray<unsigned> kLineNumbers;
    };
    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    VDescTable kDescTable;
    unsigned uiUserFlags;
    ByteCode::PackedInstructionStream kInstructions;
    unsigned short uiFunctionType;
    bool bStatic;
    BSFixedString sDocString;
    BSFixedString sSourceFilename;
    unsigned uiLineNumberCount;
    unsigned short* pLineNumbersA;
    ScriptFunction(CreationParameters& akParams);
};
}
}

inline void* operator new[](size_t size) {
    if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

// src: PC_PDB_2019 0x1427ac870
BSScript::Internal::ScriptFunction::ScriptFunction(CreationParameters& akParams)
    : sName(akParams.sName), sObjName(akParams.sObjName), sStateName(akParams.sStateName),
      kRetType(akParams.kRetType), uiUserFlags(akParams.uiUserFlags),
      uiFunctionType((unsigned short)akParams.eFunctionType), bStatic(akParams.bStatic),
      sDocString(akParams.sDocString), sSourceFilename(akParams.sSourceFilename) {
    kInstructions.Adopt(akParams.kInstructions);
    kDescTable.Adopt(akParams.kDescTable);
    unsigned count = akParams.kLineNumbers.count;
    if (count) {
        uiLineNumberCount = count;
        pLineNumbersA = new unsigned short[count];
        for (unsigned i = 0; i < uiLineNumberCount; i++) {
            unsigned v = akParams.kLineNumbers.data[i];
            unsigned short clamped = 0xffff;
            clamped = v < clamped ? (unsigned short)v : clamped;
            pLineNumbersA[i] = clamped;
        }
    } else {
        uiLineNumberCount = 0;
        pLineNumbersA = 0;
    }
}
