// src/f4staging/f4blk_142310000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <limits.h>

// @f4 0x142315960
#pragma push_macro("SF_MAX_UINT")
namespace f4m_142315960 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_SpriteDef.cpp, PlaceObject3Tag::Execute
// src: PC_PDB_2019 0x142315960

namespace Scaleform {

typedef unsigned int  UInt32;
typedef unsigned short UInt16;
typedef unsigned char UInt8;
typedef unsigned __int64 UPInt;

#define SF_MAX_UINT 0xFFFFFFFFu

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl() {}
    void FUN_14210ec90();
    void Release() { FUN_14210ec90(); }
};

template<class C>
class Ptr
{
protected:
    C* pObject;
public:
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
};

namespace Render {

class FilterSet : public RefCountVImpl {};

class __declspec(align(16)) Cxform
{
public:
    float M[2][4];
    Cxform();
};

class __declspec(align(16)) Matrix2F
{
public:
    float M[2][4];
    Matrix2F() { SetIdentity(); }
    void SetIdentity()
    {
        M[0][0] = 1; M[0][1] = 0; M[0][2] = 0; M[0][3] = 0;
        M[1][0] = 0; M[1][1] = 1; M[1][2] = 0; M[1][3] = 0;
    }
};

} // Render

namespace GFx {

struct ResourceId
{
    UInt32 Id;
    ResourceId() : Id(0x40000) {}
};

struct CharPosInfoFlags
{
    UInt16 Flags;
    CharPosInfoFlags() : Flags(0) {}
};

class CharPosInfo
{
public:
    Render::Cxform          ColorTransform;
    Render::Matrix2F        Matrix_1;
    Ptr<Render::FilterSet>  pFilters;
    float                   Ratio;
    int                     Depth;
    ResourceId              CharacterId;
    const char*             ClassName;
    UInt16                  ClipDepth;
    CharPosInfoFlags        Flags;
    UInt8                   BlendMode;
    UInt8                   Visible;

    CharPosInfo()
    {
        Ratio       = 0.0f;
        Depth       = 0;
        ClipDepth   = 0;
        BlendMode   = 0;
        ClassName   = 0;
        Visible     = 1;
    }
};

struct ASStringManager;

struct ASStringNode
{
    const char*         pData;
    ASStringManager*    pManager;
    ASStringNode*       pLower;
    UInt32              RefCount;
    UInt32              HashFlags;
    unsigned            Size;

    void AddRef() { RefCount++; }
    void Release()
    {
        if (--RefCount == 0)
            FUN_1421aca00();
    }
    void FUN_1421aca00();
};

struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* pnode = 0) : pNode(pnode) {}
    ASStringNodeHolder(const ASStringNodeHolder& other) : pNode(other.pNode) {}
    ASStringNode* pNode;
};

class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode* pnode) : ASStringNodeHolder(pnode) {}
    ASConstString(const ASConstString& other) : ASStringNodeHolder(other) {}
};

class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* pnode) : ASConstString(pnode)
    {
        pNode->AddRef();
    }
    explicit ASString(const ASConstString& src) : ASConstString(src)
    {
        pNode->AddRef();
    }
    ASString(const ASString& src) : ASConstString(src)
    {
        pNode->AddRef();
    }
    ~ASString()
    {
        pNode->Release();
    }
};

struct ASStringManager
{
    char         pad[0x40];
    ASStringNode EmptyStringNode;

    ASStringNode* FUN_1421abf60(const char* pstr);

    ASStringNode* GetEmptyStringNode()
    {
        return &EmptyStringNode;
    }
    ASString CreateEmptyString()
    {
        return ASString(GetEmptyStringNode());
    }
    ASString CreateString(const char* pstr)
    {
        return ASString(FUN_1421abf60(pstr));
    }
};

class DisplayObjectBase;
class SwfEvent;
template<class T> class ArrayLH { public: T* Data; UPInt Size; };
class CharacterCreateInfo;

class InteractiveObject
{
public:
    virtual ~InteractiveObject();
    ASStringManager* FUN_142204680() const;
    ASStringManager* GetStringManager() const { return FUN_142204680(); }
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual DisplayObjectBase* AddDisplayObject(
        const CharPosInfo& pos,
        const ASString& name,
        const ArrayLH<SwfEvent*>* peventHandlers,
        const void* pinitSource,
        unsigned createFrame = SF_MAX_UINT,
        UInt32 addFlags = 0,
        CharacterCreateInfo* pcharCreateOverride = 0,
        InteractiveObject* origChar = 0);
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void CreateAndReplaceDisplayObject(const CharPosInfo& pos, const ASString& name, DisplayObjectBase** newChar);
};

class DisplayObjContainer : public InteractiveObject
{
public:
    void FUN_142209dc0(const CharPosInfo& pos);
    void MoveDisplayObject(const CharPosInfo& pos) { FUN_142209dc0(pos); }
};

class ExecuteTag
{
public:
    virtual ~ExecuteTag();
    virtual void e1();
    virtual void e2();
    virtual void e3();
    virtual void e4();
    virtual void e5();
    virtual void e6();
    virtual void e7();
};

class GFxPlaceObjectBase : public ExecuteTag
{
public:
    typedef ArrayLH<SwfEvent*> EventArrayType;

    enum PlaceActionType
    {
        Place_Add       = 0x00,
        Place_Move      = 0x01,
        Place_Replace   = 0x02
    };

    struct UnpackedData
    {
        CharPosInfo         Pos;
        EventArrayType*     pEventHandlers;
        const char*         Name;
        PlaceActionType     PlaceType;
    };

    virtual void Unpack(UnpackedData& data) = 0;
};

typedef GFxPlaceObjectBase PlaceObjectTag;

class PlaceObject3Tag : public GFxPlaceObjectBase
{
    UInt8* pData;
public:
    virtual void Unpack(PlaceObjectTag::UnpackedData& data);
    virtual void Execute(DisplayObjContainer* m);
};

void PlaceObject3Tag::Execute(DisplayObjContainer* m)
{
    PlaceObjectTag::UnpackedData data;
    Unpack(data);
    switch (data.PlaceType)
    {
    case PlaceObjectTag::Place_Add:
        {
            ASStringManager* psm = m->GetStringManager();
            ASString       sname((data.Name == 0) ?
                psm->CreateEmptyString() : psm->CreateString(data.Name));
            m->AddDisplayObject
                (data.Pos, sname, data.pEventHandlers, 0,
                 SF_MAX_UINT, 4);
        }
        break;

    case PlaceObjectTag::Place_Move:
        m->MoveDisplayObject(data.Pos);
        break;

    case PlaceObjectTag::Place_Replace:
        {
            ASStringManager* psm = m->GetStringManager();
            ASString       sname((data.Name == 0) ? psm->CreateEmptyString() : psm->CreateString(data.Name));
            DisplayObjectBase*  newChar;
            m->CreateAndReplaceDisplayObject(data.Pos, sname, &newChar);
        }
        break;
    }
}

}}
}   // namespace f4m_142315960
#pragma pop_macro("SF_MAX_UINT")

// @f4 0x142315bc0
namespace f4m_142315bc0 {
// src: PC_PDB_2019 0x142315bc0 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    class ArrayDefaultPolicy;
    template <class T, int Id, class Policy> class ArrayLH;

    // src: PDB 1.10.155 (slot 0, Release)
    class RefCountImpl
    {
    public:
        virtual ~RefCountImpl();

        void FUN_14210ec90();   // RefCountImpl::Release (src: PDB 1.10.155)

        uint8_t unknown008[0x8];
    };

    // src: PDB 1.10.155 (member, constructor, destructor)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr()
        {
            if (pObject)
            {
                pObject->FUN_14210ec90();
            }
        }

        T* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (enum value)
        enum BlendMode
        {
            Blend_None = 0
        };

        // src: PDB 1.10.155 (member, constructor)
        class Cxform
        {
        public:
            Cxform();

            float M[2][4];
        };

        template <class T> class Matrix2x4Data;
        template <class T> class Matrix2x4;

        // src: PDB 1.10.155 (member; 16-byte alignment as the library declares it)
        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        // src: PDB 1.10.155 (base, constructor, SetIdentity)
        template <>
        class Matrix2x4<float> : public Matrix2x4Data<float>
        {
        public:
            Matrix2x4() { SetIdentity(); }

            void SetIdentity()
            {
                M[0][0] = 1.0f;
                M[0][1] = 0.0f;
                M[0][2] = 0.0f;
                M[0][3] = 0.0f;
                M[1][0] = 0.0f;
                M[1][1] = 1.0f;
                M[1][2] = 0.0f;
                M[1][3] = 0.0f;
            }
        };

        // src: PDB 1.10.155 (base)
        class FilterSet : public RefCountImpl
        {
        };
    }

    namespace GFx
    {
        class SwfEvent;
        struct CharacterCreateInfo;
        class Sprite;
        class DisplayObjContainer;

        // src: PDB 1.10.155 (members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            uint8_t unknown000[0x18];
            unsigned long RefCount;
            uint8_t unknown01c[0x8];
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        class ASConstString : protected ASStringNodeHolder
        {
        };

        // src: PDB 1.10.155 (base, constructor, destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node)
            {
                pNode = node;
                pNode->AddRef();
            }
            ~ASString() { pNode->Release(); }
        };

        // src: PDB 1.10.155 (member, GetEmptyStringNode, CreateEmptyString)
        class ASStringManager
        {
        public:
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
            ASString CreateEmptyString() { return ASString(GetEmptyStringNode()); }

            uint8_t unknown000[0x40];
            ASStringNode EmptyStringNode;
        };

        // src: PDB 1.10.155 (member, constructor, InvalidId)
        class ResourceId
        {
        public:
            enum IdTypeConstants
            {
                InvalidId = 0x40000
            };

            ResourceId() : Id(InvalidId) {}

            unsigned long Id;
        };

        // src: PDB 1.10.155 (member, constructor)
        struct CharPosInfoFlags
        {
            CharPosInfoFlags() : Flags(0) {}

            unsigned short Flags;
        };

        // src: PDB 1.10.155 (members, constructor)
        class CharPosInfo
        {
        public:
            CharPosInfo()
            {
                Ratio = 0.0f;
                Depth = 0;
                ClipDepth = 0;
                BlendMode = Render::Blend_None;
                ClassName = 0;
                Visible = 1;
            }

            Render::Cxform ColorTransform;
            Render::Matrix2x4<float> Matrix_1;
            Ptr<Render::FilterSet> pFilters;
            float Ratio;
            int Depth;
            ResourceId CharacterId;
            const char* ClassName;
            unsigned short ClipDepth;
            CharPosInfoFlags Flags;
            unsigned char BlendMode;
            unsigned char Visible;
        };

        // src: PDB 1.10.155 (slots, CharToSprite_Unsafe)
        class DisplayObjectBase
        {
        public:
            virtual ~DisplayObjectBase();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknown108();
            virtual void unknown110();
            virtual void unknown118();
            virtual void unknown120();
            virtual void unknown128();
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();
            virtual void unknown148();
            virtual void unknown150();
            virtual void unknown158();
            virtual void unknown160();
            virtual void unknown168();
            virtual void unknown170();
            virtual void unknown178();
            virtual void unknown180();
            virtual void unknown188();
            virtual void unknown190();
            virtual void unknown198();
            virtual void unknown1a0();
            virtual void unknown1a8();
            virtual void unknown1b0();
            virtual void unknown1b8();
            virtual void unknown1c0();
            virtual void unknown1c8();
            virtual void unknown1d0();
            virtual void unknown1d8();
            virtual void unknown1e0();
            virtual void unknown1e8();
            virtual void unknown1f0();
            virtual void unknown1f8();
            virtual void unknown200();
            virtual void unknown208();
            virtual void unknown210();
            virtual void unknown218();
            virtual void unknown220();
            virtual void unknown228();
            virtual void unknown230();
            virtual void unknown238();
            virtual void unknown240();
            virtual void unknown248();
            virtual void unknown250();
            virtual void unknown258();
            virtual void unknown260();
            virtual void unknown268();
            virtual void unknown270();
            virtual void unknown278();
            virtual void unknown280();
            virtual void unknown288();

            Sprite* CharToSprite_Unsafe();
        };

        // src: PDB 1.10.155 (base, slots)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            virtual void unknown290();
            virtual void unknown298();
            virtual void unknown2a0();
        };

        // src: PDB 1.10.155 (base, slots, GetStringManager)
        class InteractiveObject : public DisplayObject
        {
        public:
            virtual void unknown2a8();
            virtual void unknown2b0();
            virtual void unknown2b8();
            virtual void unknown2c0();
            virtual void unknown2c8();
            virtual void unknown2d0();
            virtual void unknown2d8();
            virtual void unknown2e0();
            virtual void unknown2e8();
            virtual void unknown2f0();
            virtual void unknown2f8();
            virtual void unknown300();
            virtual void unknown308();
            virtual void unknown310();
            virtual void unknown318();
            virtual void unknown320();
            virtual void unknown328();
            virtual void unknown330();
            virtual void unknown338();
            virtual void unknown340();
            virtual void unknown348();
            virtual void unknown350();
            virtual void unknown358();
            virtual void unknown360();
            virtual void unknown368();
            virtual void unknown370();
            virtual void unknown378();
            virtual void unknown380();
            virtual void unknown388();
            virtual void unknown390();
            virtual void unknown398();
            virtual void unknown3a0();
            virtual void unknown3a8();

            ASStringManager* GetStringManager() const;
        };

        // src: PDB 1.10.155 (base, slot 118)
        class DisplayObjContainer : public InteractiveObject
        {
        public:
            virtual DisplayObjectBase* AddDisplayObject(const CharPosInfo& pos, const ASString& name,
                                                        const ArrayLH<SwfEvent*, 260, ArrayDefaultPolicy>* eventHandlers,
                                                        const void* initSource, unsigned int createFrame = UINT_MAX,
                                                        unsigned long addFlags = 0, CharacterCreateInfo* pcharCreateOverride = 0,
                                                        InteractiveObject* origChar = 0);
        };

        // src: PDB 1.10.155 (base, AddDisplayObject)
        class Sprite : public DisplayObjContainer
        {
        public:
            virtual DisplayObjectBase* AddDisplayObject(const CharPosInfo& pos, const ASString& name,
                                                        const ArrayLH<SwfEvent*, 260, ArrayDefaultPolicy>* eventHandlers,
                                                        const void* initSource, unsigned int createFrame = UINT_MAX,
                                                        unsigned long addFlags = 0, CharacterCreateInfo* pcharCreateOverride = 0,
                                                        InteractiveObject* origChar = 0);
        };

        // the caller has checked that this is a sprite
        inline Sprite* DisplayObjectBase::CharToSprite_Unsafe()
        {
            return static_cast<Sprite*>(this);
        }

        // src: PDB 1.10.155 (slots, Execute)
        class ExecuteTag
        {
        public:
            virtual ~ExecuteTag();
            virtual void Execute(DisplayObjContainer* m);
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
        };

        // src: PDB 1.10.155 (base, UnpackedData, Unpack)
        class GFxPlaceObjectBase : public ExecuteTag
        {
        public:
            struct UnpackedData
            {
                CharPosInfo Pos;
                uint8_t unknown070[0x20];
            };

            virtual void Unpack(UnpackedData& data) = 0;
        };

        // src: PDB 1.10.155 (base, Execute, Unpack)
        class PlaceObjectTag : public GFxPlaceObjectBase
        {
        public:
            virtual void Execute(DisplayObjContainer* m);
            virtual void Unpack(UnpackedData& data);
        };

        void PlaceObjectTag::Execute(DisplayObjContainer* m)
        {
            UnpackedData data;
            Unpack(data);
            ASStringManager* stringManager = m->GetStringManager();
            // 4: the display list's place-object flag
            m->CharToSprite_Unsafe()->AddDisplayObject(data.Pos, stringManager->CreateEmptyString(), 0, 0, UINT_MAX, 4);
        }
    }
}
}   // namespace f4m_142315bc0

// @f4 0x142315df0
#pragma push_macro("SF_MAX_UINT")
namespace f4m_142315df0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_SpriteDef.cpp, PlaceObject2Tag::ExecuteBase
// src: PC_PDB_2019 0x142315df0

namespace Scaleform {

typedef unsigned int  UInt32;
typedef unsigned short UInt16;
typedef unsigned char UInt8;
typedef unsigned __int64 UPInt;

#define SF_MAX_UINT 0xFFFFFFFFu

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl() {}
    void FUN_14210ec90();
    void Release() { FUN_14210ec90(); }
};

template<class C>
class Ptr
{
protected:
    C* pObject;
public:
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
};

namespace Render {

class FilterSet : public RefCountVImpl {};

class __declspec(align(16)) Cxform
{
public:
    float M[2][4];
    Cxform();
};

class __declspec(align(16)) Matrix2F
{
public:
    float M[2][4];
    Matrix2F() { SetIdentity(); }
    void SetIdentity()
    {
        M[0][0] = 1; M[0][1] = 0; M[0][2] = 0; M[0][3] = 0;
        M[1][0] = 0; M[1][1] = 1; M[1][2] = 0; M[1][3] = 0;
    }
};

} // Render

namespace GFx {

struct ResourceId
{
    UInt32 Id;
    ResourceId() : Id(0x40000) {}
};

struct CharPosInfoFlags
{
    UInt16 Flags;
    CharPosInfoFlags() : Flags(0) {}
};

class CharPosInfo
{
public:
    Render::Cxform          ColorTransform;
    Render::Matrix2F        Matrix_1;
    Ptr<Render::FilterSet>  pFilters;
    float                   Ratio;
    int                     Depth;
    ResourceId              CharacterId;
    const char*             ClassName;
    UInt16                  ClipDepth;
    CharPosInfoFlags        Flags;
    UInt8                   BlendMode;
    UInt8                   Visible;

    CharPosInfo()
    {
        Ratio       = 0.0f;
        Depth       = 0;
        ClipDepth   = 0;
        BlendMode   = 0;
        ClassName   = 0;
        Visible     = 1;
    }
};

struct ASStringManager;

struct ASStringNode
{
    const char*         pData;
    ASStringManager*    pManager;
    ASStringNode*       pLower;
    UInt32              RefCount;
    UInt32              HashFlags;
    unsigned            Size;

    void AddRef() { RefCount++; }
    void Release()
    {
        if (--RefCount == 0)
            FUN_1421aca00();
    }
    void FUN_1421aca00();
};

struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* pnode = 0) : pNode(pnode) {}
    ASStringNodeHolder(const ASStringNodeHolder& other) : pNode(other.pNode) {}
    ASStringNode* pNode;
};

class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode* pnode) : ASStringNodeHolder(pnode) {}
    ASConstString(const ASConstString& other) : ASStringNodeHolder(other) {}
};

class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* pnode) : ASConstString(pnode)
    {
        pNode->AddRef();
    }
    explicit ASString(const ASConstString& src) : ASConstString(src)
    {
        pNode->AddRef();
    }
    ASString(const ASString& src) : ASConstString(src)
    {
        pNode->AddRef();
    }
    ~ASString()
    {
        pNode->Release();
    }
};

struct ASStringManager
{
    char         pad[0x40];
    ASStringNode EmptyStringNode;

    ASStringNode* FUN_1421abf60(const char* pstr);

    ASStringNode* GetEmptyStringNode()
    {
        return &EmptyStringNode;
    }
    ASString CreateEmptyString()
    {
        return ASString(GetEmptyStringNode());
    }
    ASString CreateString(const char* pstr)
    {
        return ASString(FUN_1421abf60(pstr));
    }
};

class DisplayObjectBase;
class SwfEvent;
template<class T> class ArrayLH { public: T* Data; UPInt Size; };
class CharacterCreateInfo;

class InteractiveObject
{
public:
    virtual ~InteractiveObject();
    ASStringManager* FUN_142204680() const;
    ASStringManager* GetStringManager() const { return FUN_142204680(); }
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual DisplayObjectBase* AddDisplayObject(
        const CharPosInfo& pos,
        const ASString& name,
        const ArrayLH<SwfEvent*>* peventHandlers,
        const void* pinitSource,
        unsigned createFrame = SF_MAX_UINT,
        UInt32 addFlags = 0,
        CharacterCreateInfo* pcharCreateOverride = 0,
        InteractiveObject* origChar = 0);
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void CreateAndReplaceDisplayObject(const CharPosInfo& pos, const ASString& name, DisplayObjectBase** newChar);
};

class DisplayObjContainer : public InteractiveObject
{
public:
    void FUN_142209dc0(const CharPosInfo& pos);
    void MoveDisplayObject(const CharPosInfo& pos) { FUN_142209dc0(pos); }
};

class ExecuteTag
{
public:
    virtual ~ExecuteTag();
};

class GFxPlaceObjectBase : public ExecuteTag
{
public:
    typedef ArrayLH<SwfEvent*> EventArrayType;

    enum PlaceActionType
    {
        Place_Add       = 0x00,
        Place_Move      = 0x01,
        Place_Replace   = 0x02
    };

    struct UnpackedData
    {
        CharPosInfo         Pos;
        EventArrayType*     pEventHandlers;
        const char*         Name;
        PlaceActionType     PlaceType;
    };
};

typedef GFxPlaceObjectBase PlaceObjectTag;

class PlaceObject2Tag : public GFxPlaceObjectBase
{
    UInt8* pData;
protected:
    void FUN_1423181e0(PlaceObjectTag::UnpackedData& data, UInt8 version);
    void UnpackBase(PlaceObjectTag::UnpackedData& data, UInt8 version) { FUN_1423181e0(data, version); }
    void ExecuteBase(DisplayObjContainer* m, UInt8 version);
};

void PlaceObject2Tag::ExecuteBase(DisplayObjContainer* m, UInt8 version)
{
    PlaceObjectTag::UnpackedData data;
    UnpackBase(data, version);
    switch (data.PlaceType)
    {
    case PlaceObjectTag::Place_Add:
        {
            ASStringManager* psm = m->GetStringManager();
            ASString       sname((data.Name == 0) ?
                psm->CreateEmptyString() : psm->CreateString(data.Name));
            m->AddDisplayObject
                (data.Pos, sname, data.pEventHandlers, 0,
                 SF_MAX_UINT, 4);
        }
        break;

    case PlaceObjectTag::Place_Move:
        m->MoveDisplayObject(data.Pos);
        break;

    case PlaceObjectTag::Place_Replace:
        {
            ASStringManager* psm = m->GetStringManager();
            ASString       sname((data.Name == 0) ? psm->CreateEmptyString() : psm->CreateString(data.Name));
            DisplayObjectBase*  newChar;
            m->CreateAndReplaceDisplayObject(data.Pos, sname, &newChar);
        }
        break;
    }
}

}}


}   // namespace f4m_142315df0
#pragma pop_macro("SF_MAX_UINT")
