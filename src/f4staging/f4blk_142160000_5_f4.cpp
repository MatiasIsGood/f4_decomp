// src/f4staging/f4blk_142160000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142165130
namespace f4m_142165130 {
namespace Scaleform {

class StringDataPtr
{
public:
    const char*      pStr;
    unsigned __int64 Size;
};

template <class T>
class Pickable
{
public:
    explicit Pickable(T* p) : pV(p) { if (pV) pV->AddRef(); }

    T* pV;
};

namespace GFx {

struct ASStringNode
{
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }

    const char*            pData;
    class ASStringManager* pManager;
    ASStringNode*          pLower;
    int                    RefCount;   // at 0x18
};

class ASStringManager
{
public:
    ASStringNode* CreateStringNode(const char* pstr, unsigned __int64 length);

    unsigned __int64 uiUnknown00;   // meaning unknown
    unsigned __int64 uiUnknown08;
    unsigned __int64 uiUnknown10;
    unsigned __int64 uiUnknown18;
    unsigned __int64 uiUnknown20;
    unsigned __int64 uiUnknown28;
    unsigned __int64 uiUnknown30;
    unsigned __int64 uiUnknown38;
    ASStringNode     EmptyStringNode;   // guessed name, at 0x40
};

class ASConstString
{
public:
    explicit ASConstString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ~ASConstString() { pNode->Release(); }

    ASStringNode* pNode;
};

class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* pnode) : ASConstString(pnode) {}

    void operator=(const ASString& src)
    {
        ASStringNode* pnode = src.pNode;
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }
};

namespace AS3 {

// Guessed: the AS3 string manager holds the built-in string nodes, then the GFx string manager.
class StringManager
{
public:
    ASString CreateEmptyString() const { return ASString(&pStringManager->EmptyStringNode); }
    ASString CreateString(const StringDataPtr& str) const
    {
        return ASString(pStringManager->CreateStringNode(str.pStr, str.Size));
    }

    ASStringNode*    Builtins[65];
    ASStringManager* pStringManager;   // at 0x208
};

namespace Abc {

class StringView
{
public:
    StringDataPtr ToStringDataPtr() const;

    const char* pData;   // guessed name
};

class Multiname
{
public:
    unsigned int GetNameInd() const { return NameInd; }

    int uiUnknown00;   // meaning unknown
    int uiUnknown04;
    unsigned int NameInd;   // guessed name, at 0x08
    int uiUnknown0C;
};

template <class T>
class ArrayData
{
public:
    const T& operator[](unsigned __int64 i) const { return Data[i]; }

    T*               Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

// Guessed: the constant pool of an ABC file.
class File
{
public:
    const StringView& GetString(unsigned __int64 ind) const { return Strings[ind]; }
    const Multiname& GetMultiname(unsigned __int64 ind) const { return Multinames[ind]; }

    unsigned __int64       uiUnknown00;   // meaning unknown
    unsigned __int64       uiUnknown08;
    unsigned __int64       uiUnknown10;
    unsigned __int64       uiUnknown18;
    unsigned __int64       uiUnknown20;
    unsigned __int64       uiUnknown28;
    unsigned __int64       uiUnknown30;
    unsigned __int64       uiUnknown38;
    unsigned __int64       uiUnknown40;
    unsigned __int64       uiUnknown48;
    unsigned __int64       uiUnknown50;
    unsigned __int64       uiUnknown58;
    unsigned __int64       uiUnknown60;
    ArrayData<StringView>  Strings;       // guessed name, at 0x68
    unsigned __int64       uiUnknown80;
    unsigned __int64       uiUnknown88;
    unsigned __int64       uiUnknown90;
    unsigned __int64       uiUnknown98;
    unsigned __int64       uiUnknownA0;
    unsigned __int64       uiUnknownA8;
    ArrayData<Multiname>   Multinames;    // guessed name, at 0xB0
};

class MethodBodyInfo
{
public:
    class ExceptionInfo
    {
    public:
        int GetExceptionTypeInd() const { return exc_type_ind; }
        unsigned int GetVariableNameInd() const { return var_name_ind; }

        int from;
        int to;
        int target;
        int exc_type_ind;
        unsigned int var_name_ind;
    };
};

}

class VMAbcFile
{
public:
    const Abc::File& GetAbcFile() const { return *File; }

    unsigned __int64 uiUnknown00;   // meaning unknown (VMFile base)
    unsigned __int64 uiUnknown08;
    unsigned __int64 uiUnknown10;
    unsigned __int64 uiUnknown18;
    unsigned __int64 uiUnknown20;
    unsigned __int64 uiUnknown28;
    unsigned __int64 uiUnknown30;
    unsigned __int64 uiUnknown38;
    unsigned __int64 uiUnknown40;
    unsigned __int64 uiUnknown48;
    unsigned __int64 uiUnknown50;
    unsigned __int64 uiUnknown58;
    unsigned __int64 uiUnknown60;
    unsigned __int64 uiUnknown68;
    unsigned __int64 uiUnknown70;
    unsigned __int64 uiUnknown78;
    unsigned __int64 uiUnknown80;
    unsigned __int64 uiUnknown88;
    unsigned __int64 uiUnknown90;
    Abc::File*       File;   // at 0x98 (Ptr<Abc::File>)
};

class SlotInfo
{
public:
    enum BindingType
    {
        BT_Unknown,
        BT_ValueArray,
        BT_Value     // guessed name
    };
};

class AbsoluteIndex
{
public:
    explicit AbsoluteIndex(__int64 ind) : Index(ind) {}

    __int64 Index;
};

namespace Instances {
namespace fl {

class Namespace
{
public:
    void AddRef() const { RefCount = (RefCount + 1) & 0x8FBFFFFF; }

    unsigned __int64     uiUnknown00;   // meaning unknown
    unsigned __int64     uiUnknown08;
    unsigned __int64     uiUnknown10;
    unsigned __int64     uiUnknown18;
    mutable unsigned int RefCount;      // at 0x20
};

}
}

class VM
{
public:
    StringManager& GetStringManager() const { return *StringManagerRef; }
    Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }

    unsigned __int64          uiUnknown00;   // meaning unknown
    unsigned __int64          uiUnknown08;
    StringManager*            StringManagerRef;   // at 0x10
    unsigned __int64          uiUnknown18;
    unsigned __int64          uiUnknown20;
    unsigned __int64          uiUnknown28;
    unsigned __int64          uiUnknown30;
    unsigned __int64          uiUnknown38;
    unsigned __int64          uiUnknown40;
    unsigned __int64          uiUnknown48;
    unsigned __int64          uiUnknown50;
    unsigned __int64          uiUnknown58;
    unsigned __int64          uiUnknown60;
    unsigned __int64          uiUnknown68;
    unsigned __int64          uiUnknown70;
    unsigned __int64          uiUnknown78;
    unsigned __int64          uiUnknown80;
    unsigned __int64          uiUnknown88;
    unsigned __int64          uiUnknown90;
    unsigned __int64          uiUnknown98;
    unsigned __int64          uiUnknownA0;
    unsigned __int64          uiUnknownA8;
    unsigned __int64          uiUnknownB0;
    unsigned __int64          uiUnknownB8;
    unsigned __int64          uiUnknownC0;
    unsigned __int64          uiUnknownC8;
    unsigned __int64          uiUnknownD0;
    unsigned __int64          uiUnknownD8;
    unsigned __int64          uiUnknownE0;
    unsigned __int64          uiUnknownE8;
    unsigned __int64          uiUnknownF0;
    unsigned __int64          uiUnknownF8;
    unsigned __int64          uiUnknown100;
    unsigned __int64          uiUnknown108;
    unsigned __int64          uiUnknown110;
    unsigned __int64          uiUnknown118;
    unsigned __int64          uiUnknown120;
    unsigned __int64          uiUnknown128;
    unsigned __int64          uiUnknown130;
    unsigned __int64          uiUnknown138;
    unsigned __int64          uiUnknown140;
    unsigned __int64          uiUnknown148;
    unsigned __int64          uiUnknown150;
    unsigned __int64          uiUnknown158;
    unsigned __int64          uiUnknown160;
    unsigned __int64          uiUnknown168;
    unsigned __int64          uiUnknown170;
    unsigned __int64          uiUnknown178;
    unsigned __int64          uiUnknown180;
    unsigned __int64          uiUnknown188;
    unsigned __int64          uiUnknown190;
    unsigned __int64          uiUnknown198;
    unsigned __int64          uiUnknown1A0;
    Instances::fl::Namespace* PublicNamespace;   // at 0x1A8
};

struct ClassInfo;

// Guessed name for the traits kind stored at 0x78.
enum BuiltinTraitsType
{
    Traits_Catch = 16
};

class Traits
{
public:
    unsigned __int64 vptrSlot;

    VM& GetVM() const { return *pVM; }
    void SetTraitsType(BuiltinTraitsType t) { TraitsType = t; }

protected:
    SlotInfo::BindingType GetBindingType(VMAbcFile& file, const Abc::Multiname& mn) const;
    void AddSlot(const ASString& name, Pickable<const Instances::fl::Namespace> ns,
                 SlotInfo::BindingType bt, AbsoluteIndex offset, bool isConst);
    void CalculateMemSize(unsigned int instanceSize);

public:
    unsigned __int64  uiUnknown08;   // meaning unknown
    unsigned __int64  uiUnknown10;
    unsigned __int64  uiUnknown18;
    unsigned __int64  uiUnknown20;
    unsigned __int64  uiUnknown28;
    unsigned __int64  uiUnknown30;
    unsigned __int64  uiUnknown38;
    unsigned __int64  uiUnknown40;
    unsigned __int64  uiUnknown48;
    unsigned __int64  uiUnknown50;
    unsigned __int64  uiUnknown58;
    unsigned __int64  uiUnknown60;
    unsigned __int64  uiUnknown68;
    unsigned __int64  uiUnknown70;
    BuiltinTraitsType TraitsType;   // guessed name, at 0x78
    unsigned int      uiUnknown7C;
    VM*               pVM;          // at 0x80
};

namespace InstanceTraits {

class Traits : public AS3::Traits
{
};

class CTraits : public Traits
{
public:
    CTraits(VM& vm, const ClassInfo& ci);
};

namespace fl {

class Catch : public CTraits
{
public:
    Catch(VMAbcFile& file, VM& vm, const Abc::MethodBodyInfo::ExceptionInfo& e);
};

}
}
}
}
}

using namespace Scaleform;
using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

// Class info of the Catch class (real symbol not bound in the symbol map).
extern "C" const ClassInfo DAT_142ebe000;
extern "C" unsigned char DAT_142ebfbe0[];
// Vtable of the Catch class.


// src: PC_PDB_2019 0x142165130
Scaleform::GFx::AS3::InstanceTraits::fl::Catch::Catch(Scaleform::GFx::AS3::VMAbcFile& file, Scaleform::GFx::AS3::VM& vm, Scaleform::GFx::AS3::Abc::MethodBodyInfo::ExceptionInfo const& e)
    : CTraits(vm, DAT_142ebe000)
{
    vptrSlot = 0;
    SetTraitsType(Traits_Catch);
    *(void**)this = DAT_142ebfbe0;

    StringManager& sm = vm.GetStringManager();
    ASString name = sm.CreateEmptyString();
    if (e.GetVariableNameInd() != 0)
    {
        const Abc::File& abc = file.GetAbcFile();
        const Abc::Multiname& mn = abc.GetMultiname(e.GetVariableNameInd());
        StringDataPtr str = abc.GetString(mn.GetNameInd()).ToStringDataPtr();
        name = sm.CreateString(str);
    }

    SlotInfo::BindingType bt = SlotInfo::BT_Value;
    if (e.GetExceptionTypeInd() != 0)
        bt = GetBindingType(file, file.GetAbcFile().GetMultiname(e.GetExceptionTypeInd()));

    AddSlot(name, Pickable<const Instances::fl::Namespace>(&GetVM().GetPublicNamespace()), bt, AbsoluteIndex(0), false);
    CalculateMemSize(0x40);   // size of the Catch instance
}
}   // namespace f4m_142165130
