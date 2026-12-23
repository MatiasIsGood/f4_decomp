// src/f4staging/f4blk_142240000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x14224eb70
namespace f4m_14224eb70 {
namespace Scaleform {
namespace Render { class TreeNode; }
namespace GFx {

class MovieDefImpl;

// The interned string node of the GFx string manager (layout from its use here; RefCount at 0x18).
class ASStringNode
{
public:
    void ReleaseNode();

    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;              // 0x00
    void* pManager;                 // 0x08
    ASStringNode* pNextAlloc;       // 0x10
    int RefCount;                   // 0x18
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    const char* ToCStr() const { return pNode->pData; }

    ASStringNode* pNode;
};

class ASStringManager
{
public:
    ASString CreateEmptyString() { return ASString(&EmptyStringNode); }

    void* unk00;            // 0x00
    void* unk08;            // 0x08
    void* unk10;            // 0x10
    void* unk18;            // 0x18
    void* unk20;            // 0x20
    void* unk28;            // 0x28
    void* unk30;            // 0x30
    void* unk38;            // 0x38
    ASStringNode EmptyStringNode;   // 0x40
};

namespace AS3 {

class VMAppDomain;
class Traits;
class VM;

template <class T>
class SPtr
{
public:
    T* GetPtr() const { return pObject; }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    SPtr& SetPtr(T* p);

    T* pObject;
};

class CheckResult
{
public:
    operator bool() const { return Result; }
    bool Result;
};

class Value
{
public:
    CheckResult Convert2String(ASString& result) const;
    bool Convert2Boolean() const;

    void* GetObject() const { return value.VObj; }

    unsigned long Flags;            // 0x00
    void* Bonus;                    // 0x08
    union VU
    {
        void* VObj;
        double VNumber;
    } value;                        // 0x10
    void* value2;                   // 0x18
};

class StringManager
{
public:
    ASStringManager* GetStringManager() const { return pStringManager; }
    ASString CreateEmptyString() { return pStringManager->CreateEmptyString(); }

    ASString Builtins[65];          // 0x000 (builtin strings; the count is inferred from the offset)
    ASStringManager* pStringManager;   // 0x208
};

class VM
{
public:
    bool IsOfType(const Value& v, const char* type_name, VMAppDomain& appDomain);
    StringManager& GetStringManager() const { return *StringManagerRef; }
    VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }

    void* unk00;                    // 0x00
    void* unk08;                    // 0x08
    StringManager* StringManagerRef;   // 0x10
    void* unk18;            // 0x18
    void* unk20;            // 0x20
    void* unk28;            // 0x28
    void* unk30;            // 0x30
    void* unk38;            // 0x38
    void* unk40;            // 0x40
    void* unk48;            // 0x48
    void* unk50;            // 0x50
    void* unk58;            // 0x58
    void* unk60;            // 0x60
    void* unk68;            // 0x68
    void* unk70;            // 0x70
    void* unk78;            // 0x78
    void* unk80;            // 0x80
    void* unk88;            // 0x88
    void* unk90;            // 0x90
    void* unk98;            // 0x98
    void* unkA0;            // 0xa0
    void* unkA8;            // 0xa8
    void* unkB0;            // 0xb0
    void* unkB8;            // 0xb8
    void* unkC0;            // 0xc0
    void* unkC8;            // 0xc8
    void* unkD0;            // 0xd0
    void* unkD8;            // 0xd8
    void* unkE0;            // 0xe0
    void* unkE8;            // 0xe8
    void* unkF0;            // 0xf0
    void* unkF8;            // 0xf8
    void* unk100;           // 0x100
    void* unk108;           // 0x108
    void* unk110;           // 0x110
    void* unk118;           // 0x118
    void* unk120;           // 0x120
    void* unk128;           // 0x128
    void* unk130;           // 0x130
    void* unk138;           // 0x138
    void* unk140;           // 0x140
    void* unk148;           // 0x148
    void* unk150;           // 0x150
    void* unk158;           // 0x158
    void* unk160;           // 0x160
    void* unk168;           // 0x168
    void* unk170;           // 0x170
    void* unk178;           // 0x178
    void* unk180;           // 0x180
    void* unk188;           // 0x188
    void* unk190;           // 0x190
    void* unk198;           // 0x198
    VMAppDomain* CurrentDomain;     // 0x1a0
};

class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    void* unk00;            // 0x00
    void* unk08;            // 0x08
    void* unk10;            // 0x10
    void* unk18;            // 0x18
    void* unk20;            // 0x20
    void* unk28;            // 0x28
    void* unk30;            // 0x30
    void* unk38;            // 0x38
    void* unk40;            // 0x40
    void* unk48;            // 0x48
    void* unk50;            // 0x50
    void* unk58;            // 0x58
    void* unk60;            // 0x60
    void* unk68;            // 0x68
    void* unk70;            // 0x70
    void* unk78;            // 0x78
    VM* pVM;                        // 0x80
};

class AvmBitmap
{
public:
    void SetResourceMovieDef(MovieDefImpl* md);
    Render::TreeNode* RecreateRenderNode() const;
};

namespace Instances {
namespace fl_display {

class BitmapData
{
public:
    MovieDefImpl* GetMovieDef() const { return pDefImpl; }

    void* unk00;            // 0x00
    void* unk08;            // 0x08
    void* unk10;            // 0x10
    void* unk18;            // 0x18
    void* unk20;            // 0x20
    void* unk28;            // 0x28
    void* unk30;            // 0x30
    void* unk38;            // 0x38
    void* unk40;            // 0x40
    void* unk48;            // 0x48
    MovieDefImpl* pDefImpl;         // 0x50
};

class DisplayObject
{
public:
    virtual ~DisplayObject();
    VM& GetVM() const { return pTraits->GetVM(); }

    void* unk08;                    // 0x08
    void* unk10;                    // 0x10
    void* unk18;                    // 0x18
    void* unk20;                    // 0x20
    SPtr<Traits> pTraits;           // 0x28
    void* unk30;            // 0x30
    void* unk38;            // 0x38
    void* unk40;            // 0x40
    void* unk48;            // 0x48
    void* unk50;            // 0x50
    void* unk58;            // 0x58
    AvmBitmap* pDispObj;            // 0x60
    void* unk68;                    // 0x68
};

class Bitmap : public DisplayObject
{
public:
    enum PixelSnappingType { PixelSnapping_Never, PixelSnapping_Always, PixelSnapping_Auto };

    virtual void AS3Constructor(unsigned argc, const Value* argv);
    AvmBitmap* GetAvmBitmap() const { return pDispObj; }

protected:
    PixelSnappingType String2PixelSnapping(const char* str);

public:
    SPtr<BitmapData> pBitmapData;   // 0x70
    PixelSnappingType PixelSnapping;   // 0x78
    bool Smoothing;                 // 0x7c
};

// src: PC_PDB_2019 0x14224eb70
void Bitmap::AS3Constructor(unsigned argc, const Value* argv)
{
    if (argc >= 1)
    {
        if (GetVM().IsOfType(argv[0], "flash.display.BitmapData", GetVM().GetCurrentAppDomain()))
        {
            pBitmapData.SetPtr(static_cast<BitmapData*>(argv[0].GetObject()));
            if (GetAvmBitmap())
            {
                BitmapData* bd = pBitmapData;
                // Q14: a null bitmap data passes through as the null movie def (the game reuses the pointer)
                MovieDefImpl* md = reinterpret_cast<MovieDefImpl*>(bd);
                if (bd)
                    md = bd->GetMovieDef();
                GetAvmBitmap()->SetResourceMovieDef(md);
            }
        }
        if (argc >= 2)
        {
            ASString str = GetVM().GetStringManager().CreateEmptyString();
            if (!argv[1].Convert2String(str))
                return;
            PixelSnapping = String2PixelSnapping(str.ToCStr());
            if (argc >= 3)
                Smoothing = argv[2].Convert2Boolean();
        }
        if (GetAvmBitmap())
            GetAvmBitmap()->RecreateRenderNode();
    }
}

}
}
}
}
}
}   // namespace f4m_14224eb70

// @f4 0x14224ec90
namespace f4m_14224ec90 {
namespace Scaleform {
namespace GFx {

class ASStringManager;

class ASStringNode {
public:
    void ReleaseNode();

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pNextAlloc;
    unsigned int RefCount;
};

class ASString {
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

class VM;

class CheckResult {
public:
    CheckResult(bool aResult) : Result(aResult) {}
    operator bool() const { return Result; }

    bool Result;
};

class Value {
public:
    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;
    bool Convert2Boolean() const;

    unsigned long Flags;
    void* Bonus;
    void* pValue;
    void* pValueExtra;
};

class VM {
public:
    enum ErrorID {
        eWrongArgumentCountError = 1063
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);

        int ID;
        ASString Message;
    };
};

class Traits {
public:
    virtual ~Traits();

    VM& GetVM() const { return *pVM; }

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
    VM* pVM;
};

namespace Instances {
namespace fl {

class Object {
public:
    virtual ~Object();

    VM& GetVM() const { return pTraits->GetVM(); }

protected:
    virtual void AS3Constructor(unsigned int argc, const Value* argv);

    void* pRCC;
    void* pPrev;
    void* pNext;
    void* pDynamicAttrs;
    Traits* pTraits;
    void* pUnknown30;
    void* pUnknown38;
};

} // namespace fl

namespace fl_display {

struct RenderColor {
    unsigned int Raw;
};

class BitmapData : public fl::Object {
protected:
    virtual void AS3Constructor(unsigned int argc, const Value* argv);

    void* pImageResource;
    void* pImage;
    void* pDefImpl;
    unsigned int Width;
    unsigned int Height;
    bool Transparent;
    RenderColor ClearColor;
};

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void FUN_1420d83e0(Scaleform::GFx::AS3::VM* vm, const Scaleform::GFx::AS3::VM::Error& error);

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_display {

// src: PC_PDB_2019 0x14224ec90
void BitmapData::AS3Constructor(unsigned int argc, const Value* argv) {
    if (argc < 2) {
        VM& vm = GetVM();
        FUN_1420d83e0(&vm, VM::Error(VM::eWrongArgumentCountError, vm));
        return;
    }

    long v;
    if (!argv[0].Convert2Int32(v)) {
        return;
    }
    Width = static_cast<unsigned int>(v);
    if (!argv[1].Convert2Int32(v)) {
        return;
    }
    Height = static_cast<unsigned int>(v);

    unsigned long clearColor = 0xFFFFFFFF;
    if (argc >= 3) {
        Transparent = argv[2].Convert2Boolean();
    }
    if (argc >= 4) {
        argv[3].Convert2UInt32(clearColor);
    }
    ClearColor.Raw = clearColor;
}

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14224ec90

// @f4 0x14224ed80
namespace f4m_14224ed80 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    namespace GFx
    {
        class ASStringNode
        {
        public:
            void ReleaseNode();
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }

            const char* pData;
            void* pManager;
            void* pNextAlloc;
            unsigned RefCount;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            void operator=(const ASString& src)
            {
                src.pNode->AddRef();
                pNode->Release();
                pNode = src.pNode;
            }

            const char* ToCStr() const { return pNode->pData; }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                virtual ~RefCountBaseGC();

                void* unk08[3];
                unsigned RefCount;
            };

            class VM
            {
            public:
                enum ErrorID
                {
                    eWrongArgumentCountError = 1063
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                // VM::ThrowError (no symbol-map name)
                void ThrowArgumentError(const Error& e);
            };

            void FUN_1420d83e0(VM* vm, const VM::Error& e);
            inline void VM::ThrowArgumentError(const Error& e) { FUN_1420d83e0(this, e); }

            class Traits
            {
            public:
                virtual void vf00();
                virtual void vf08();
                virtual void vf10();
                virtual void vf18();
                virtual ASString GetName() const;

                char unk08[0x78];
                VM* pVM;
            };

            class Object : public RefCountBaseGC<328>
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                ASString GetName() const { return pTraits->GetName(); }

                Traits* pTraits;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kString = 10,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsString() const { return GetKind() == kString; }
                bool IsObjectKind() const
                {
                    switch (GetKind())
                    {
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        return true;
                    default:
                        return false;
                    }
                }
                Object* GetObject() const { return (Object*)value.VS.p1; }
                ASString AsString() const { return ASString((ASStringNode*)value.VS.p1); }

                unsigned long Flags;
                void* Bonus;
                union VU
                {
                    struct
                    {
                        void* p1;
                        void* p2;
                    } VS;
                } value;
            };

            template <class T>
            class SPtr
            {
            public:
                SPtr& SetPtr(T* p);

                T* pObject;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    public:
                        VM& GetVM() const { return *pTraits->pVM; }

                        void* unk30[2];
                    };
                }

                namespace fl_vec
                {
                    class Vector_int : public fl::Object
                    {
                    };

                    class Vector_double : public fl::Object
                    {
                    };
                }

                namespace fl_display
                {
                    class GraphicsPath : public fl::Object
                    {
                    public:
                        virtual void AS3Constructor(unsigned argc, const Value* argv);

                        SPtr<fl_vec::Vector_int> commands;
                        SPtr<fl_vec::Vector_double> data;
                        ASString Winding;
                    };

                    // src: PC_PDB_2019 0x14224ed80
                    void GraphicsPath::AS3Constructor(unsigned argc, const Value* argv)
                    {
                        if (argc > 3)
                            return GetVM().ThrowArgumentError(VM::Error(VM::eWrongArgumentCountError, GetVM()));
                        if (argc > 0)
                        {
                            if (argv[0].IsObjectKind() || strcmp(argv[0].GetObject()->GetName().ToCStr(), "Vector$int") == 0)
                                commands.SetPtr(static_cast<fl_vec::Vector_int*>(argv[0].GetObject()));
                            else
                                return;
                        }
                        if (argc > 1)
                        {
                            if (argv[1].IsObjectKind() || strcmp(argv[0].GetObject()->GetName().ToCStr(), "Vector$double") == 0)
                                data.SetPtr(static_cast<fl_vec::Vector_double*>(argv[0].GetObject()));
                            else
                                return;
                        }
                        if (argc > 2 && argv[2].IsString())
                            Winding = argv[2].AsString();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14224ed80
