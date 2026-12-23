// src/f4staging/f4blk_1420e0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420e0b40
namespace f4m_1420e0b40 {
namespace Scaleform
{
class MemoryHeap;

namespace GFx
{
class ASStringManager;

struct ASStringNode // src: reasoned string-node layout
{
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    uint32_t RefCount;

    void Release() // src: PC_PDB_2019 0x1420c65c0
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    void ReleaseNode(); // src: PC_PDB_2019 0x1421aca00
};

class ASString // src: reasoned reference-counted string layout
{
public:
    ~ASString()
    {
        pNode->Release();
    }

private:
    ASStringNode* pNode;
};

namespace AS3
{
class VM;
class FlashUI;
class StringManager;
class XMLSupport;
class ASRefCountCollector;
class GcWeakRef;
class VTable;
class Class;
class SlotInfo;
struct TypeInfo;

extern const TypeInfo DAT_142ebdf70;

class GcObject // src: reasoned garbage-collectable object prefix
{
    virtual void Finalize_GC();

    uint32_t RefCount;
    ASRefCountCollector* pCollector;
    GcObject* pNext;
    GcObject* pPrev;
};

enum BuiltinTraitsType // src: reasoned XML trait identifiers
{
    Traits_XML = 13,
    Traits_XMLList = 14
};

class Traits : public GcObject // src: symbol names and reasoned trait layout
{
    struct SlotTable
    {
        SlotInfo* Entries;
        size_t Size;
        size_t Capacity;
        void* NameIndex;
    };

    SlotTable Slots;
    VM& VMRef;
    const Traits* pParent;
    VTable* pVTable;
    Class* pConstructor;
    size_t MemSize;

public:
    enum { ClassTraitsBit = 5 };
    uint8_t Flags;
    uint32_t FixedMemSize;
    BuiltinTraitsType TraitsType;

    bool IsInstanceTraits() const // src: reasoned flag test
    {
        return (~(Flags >> ClassTraitsBit) & 1) != 0;
    }
};

class Object : public GcObject // src: reasoned object traits layout
{
public:
    const Traits* pTraits;
};

class Value // src: symbol names and reasoned value tag and payload layout
{
public:
    enum
    {
        KindMask = 0x1f,
        FirstObjectKind = 12,
        LastObjectKind = 15
    };

    uint32_t Flags;
    GcWeakRef* pWeakRef;
    Object* pObject;

    bool IsObject() const // src: PC_PDB_2019 0x1420b48b0
    {
        unsigned kind = Flags & KindMask;
        return kind >= FirstObjectKind && kind <= LastObjectKind;
    }
};

inline bool IsXMLObject(Object* object) // src: PC_PDB_2019 0x1420b5fe0
{
    if (object)
    {
        const Traits& traits = *object->pTraits;
        return traits.TraitsType == Traits_XML && traits.IsInstanceTraits();
    }
    return false;
}

inline bool IsXMLListObject(Object* object) // src: PC_PDB_2019 0x1420b5f70
{
    if (object)
    {
        const Traits& traits = *object->pTraits;
        return traits.TraitsType == Traits_XMLList && traits.IsInstanceTraits();
    }
    return false;
}

inline bool IsXMLObject(const Value& value) // src: PC_PDB_2019 0x1420b5fa0
{
    return value.IsObject() && IsXMLObject(value.pObject);
}

inline bool IsXMLListObject(const Value& value) // src: PC_PDB_2019 0x1420b5f30
{
    return value.IsObject() && IsXMLListObject(value.pObject);
}

class ValueStack // src: reasoned operand stack prefix
{
public:
    Value* pTop;
};

class VM // src: PC_PDB_2019 0x1420e0b40
{
public:
    enum ErrorID
    {
        FilterError = 1123 // src: reasoned identifier for the filter operand type error
    };

    class Error // src: PC_PDB_2019 0x14205fb80
    {
    public:
        Error(ErrorID id, VM& vm);

    private:
        ErrorID Id;
        ASString Message;
    };

    void exec_checkfilter();

private:
    void ThrowErrorInternal(const Error& error, const TypeInfo& type); // src: PC_PDB_2019 0x1420d8400
    void ThrowTypeError(const Error& error) // src: PC_PDB_2019 0x1420d87e0
    {
        ThrowErrorInternal(error, DAT_142ebdf70);
    }

    virtual ~VM();

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    ASRefCountCollector* GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* MHeap;
    XMLSupport* XMLSupport_;
    ValueStack OpStack;
};

// src: PC_PDB_2019 0x1420e0b40
void VM::exec_checkfilter()
{
    const Value& operand = *OpStack.pTop;
    if (IsXMLObject(operand) || IsXMLListObject(operand))
        return;

    ThrowTypeError(Error(FilterError, *this));
}
}
}
}
}   // namespace f4m_1420e0b40

// @f4 0x1420e0be0
namespace f4m_1420e0be0 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    char pad00[0x18];
    unsigned int RefCount;

    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;

    ~ASString() {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0)
            p->ReleaseNode();
    }
};

namespace AS3 {

class Value;
struct TypeInfo {};

extern const TypeInfo DAT_142ebdf70;
extern const TypeInfo DAT_142ebdb48;

namespace Abc {
class Multiname {
public:
    char pad00[0xC];
    unsigned int Flags;

    bool IsAttr() const { return (Flags & 3) == 1; }
    bool HasName() const { return ((Flags >> 2) & 1) != 0; }
};
}

class VMFile;

namespace ClassTraits {
class Traits {
public:
    virtual void v0() const;
    virtual void v1() const;
    virtual void v2() const;
    virtual void v3() const;
    virtual void v4() const;
    virtual void v5() const;
    virtual void v6() const;
    virtual void v7() const;
    virtual void v8() const;
    virtual void v9() const;
    virtual void v10() const;
    virtual bool Coerce(const Value& value, Value& result) const; // +0x58
};
}

class VM {
public:
    enum ErrorID {
        eCheckTypeFailedError = 0x40A,
        eVerifyError = 0x42D,
        eTypeCoercionFailed = 0x436
    };

    class Error {
    public:
        int ID;
        int pad04;
        ASString Message;

        Error(ErrorID id, VM& vm);
    };

private:
    void ThrowErrorInternal(const Error& e, const TypeInfo& ti);

public:
    char pad00[0x40];
    Value* pOpStackCurrent;

    const ClassTraits::Traits* Resolve2ClassTraits(VMFile& file, const Abc::Multiname& mn);
    void exec_coerce(VMFile& file, const Abc::Multiname& mn);
};

void VM::exec_coerce(VMFile& file, const Abc::Multiname& mn) {
    if (mn.IsAttr() && !mn.HasName()) {
        ThrowErrorInternal(Error(eTypeCoercionFailed, *this), DAT_142ebdf70);
        return;
    }
    Value& v = *pOpStackCurrent;
    const ClassTraits::Traits* ct = Resolve2ClassTraits(file, mn);
    if (ct) {
        if (!ct->Coerce(v, v)) {
            ThrowErrorInternal(Error(eCheckTypeFailedError, *this), DAT_142ebdf70);
        }
    } else {
        ThrowErrorInternal(Error(eVerifyError, *this), DAT_142ebdb48);
    }
}

}
}
}
}   // namespace f4m_1420e0be0

// @f4 0x1420e0d20
namespace f4m_1420e0d20 {
// src: PC_PDB_2019 0x1420e0d20
namespace Scaleform {
namespace GFx {

class ASStringManager;

class ASStringNode
{
public:
    const char*      pData;          // 00
    ASStringManager* pManager;       // 08
    ASStringNode*    pNextAlloc;     // 10
    unsigned int     RefCount;       // 18
    unsigned int     HashFlags;      // 1C
    unsigned int     Size;           // 20

    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
    void ReleaseNode();
};

class ASStringManager
{
public:
    void* pUnknown00; void* pUnknown08; void* pUnknown10; void* pUnknown18;
    void* pUnknown20; void* pUnknown28; void* pUnknown30; void* pUnknown38;
    ASStringNode EmptyStringNode;    // 40
    ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
};

class ASString
{
public:
    ASStringNode* pNode;
    explicit ASString(ASStringNode* p) : pNode(p) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
};

namespace AS3 {

class CheckResult
{
public:
    bool Result;
    operator bool() const { return Result; }
};

class Value
{
public:
    enum KindType { kUndefined = 0, kThunkFunction = 10, kObject = 12, kClass = 13, kFunction = 14, kNamespace = 15 };
    unsigned int Flags;     // 00
    void*        Bonus;     // 08
    void*        pObj;      // 10
    void*        pUnknown18;

    KindType GetKind() const { return (KindType)(Flags & 0x1F); }
    bool IsUndefined() const { return GetKind() == kUndefined; }
    bool IsObjectStrict() const
    {
        KindType k = GetKind();
        return (k >= kObject && k <= kNamespace) || k == kThunkFunction;
    }
    bool IsNull() const { return IsObjectStrict() && pObj == 0; }
    bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }

    CheckResult Convert2String(ASString& result) const;
    void Assign(const ASString& v);
    void SetNull();
};

class StringManager
{
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    void* pUnknown178;
    void* pUnknown180;
    void* pUnknown188;
    void* pUnknown190;
    void* pUnknown198;
    void* pUnknown1A0;
    void* pUnknown1A8;
    void* pUnknown1B0;
    void* pUnknown1B8;
    void* pUnknown1C0;
    void* pUnknown1C8;
    void* pUnknown1D0;
    void* pUnknown1D8;
    void* pUnknown1E0;
    void* pUnknown1E8;
    void* pUnknown1F0;
    void* pUnknown1F8;
    void* pUnknown200;
    ASStringManager* pStringManager; // 208
    ASStringNode* GetEmptyStringNode() const { return pStringManager->GetEmptyStringNode(); }
    ASString CreateEmptyString() const { return ASString(GetEmptyStringNode()); }
};

class ValueStack
{
public:
    Value* pCurrent;
    Value& Top0() { return *pCurrent; }
};

class VM
{
public:
    void*           vtable;          // 00
    bool            Initialized;     // 08
    bool            InDestructor;    // 09
    bool            LoadingAbcFile;  // 0A
    StringManager&  StringManagerRef;// 10
    void*           GC;              // 18
    void*           UI;              // 20
    int             InInitializer;   // 28
    void*           MHeap;           // 30
    void*           XMLSupport_;     // 38
    ValueStack      OpStack;         // 40

    void exec_coerce_s();
};

void VM::exec_coerce_s()
{
    Value& v = OpStack.Top0();
    if (v.IsNullOrUndefined())
        v.SetNull();
    else
    {
        ASString r = StringManagerRef.CreateEmptyString();
        if (v.Convert2String(r))
            v.Assign(r);
    }
}

}}}
}   // namespace f4m_1420e0d20
