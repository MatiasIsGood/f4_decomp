// src/f4staging/f4blk_142310000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142317d10
namespace f4m_142317d10 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_SpriteDef.cpp, TimelineSnapshot::SourceTags::Unpack
// src: PC_PDB_2019 0x142317d10

namespace Scaleform {

typedef unsigned char  UInt8;
typedef unsigned short UInt16;
typedef unsigned int   UInt32;

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();
    void AddRef();
    void Release();
};

template<class C> class Ptr
{
public:
    C* pObject;
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    Ptr<C>& operator=(const Ptr<C>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        if (pObject) pObject->Release();
        pObject = src.pObject;
        return *this;
    }
};

namespace Render {
class FilterSet : public RefCountVImpl {};
class __declspec(align(16)) Cxform
{
public:
    unsigned long long M[4];
    Cxform();
};
class __declspec(align(16)) Matrix2F
{
public:
    float M[2][4];
    Matrix2F()
    {
        M[0][0] = 1.0f; M[0][1] = 0.0f; M[0][2] = 0.0f; M[0][3] = 0.0f;
        M[1][0] = 0.0f; M[1][1] = 1.0f; M[1][2] = 0.0f; M[1][3] = 0.0f;
    }
};
}

namespace GFx {

class ResourceId
{
public:
    UInt32 Id;
    ResourceId() : Id(0x40000) {}
};

struct CharPosInfoFlags
{
    UInt16 Flags;
    CharPosInfoFlags() : Flags(0) {}
};

__declspec(align(16)) class CharPosInfo
{
public:
    Render::Cxform      ColorTransform;
    Render::Matrix2F    Matrix_1;
    Ptr<Render::FilterSet> pFilters;
    float               Ratio;
    int                 Depth;
    ResourceId          CharacterId;
    const char*         ClassName;
    UInt16              ClipDepth;
    CharPosInfoFlags    Flags;
    UInt8               BlendMode;
    UInt8               Visible;

    CharPosInfo()
    {
        Ratio = 0.0f;
        Depth = 0;
        ClipDepth = 0;
        BlendMode = 0;
        ClassName = 0;
        Visible = 1;
    }
    void SetMatrixFlag()      { Flags.Flags |= 0x004; }
    void SetCxFormFlag()      { Flags.Flags |= 0x008; }
    void SetBlendModeFlag()   { Flags.Flags |= 0x080; }
    void SetFiltersFlag()     { Flags.Flags |= 0x020; }
    void SetDepthFlag()       { Flags.Flags |= 0x001; }
    void SetClipDepthFlag()   { Flags.Flags |= 0x040; }
    void SetRatioFlag()       { Flags.Flags |= 0x010; }
    void SetCharacterIdFlag() { Flags.Flags |= 0x002; }
    void SetClassNameFlag()   { Flags.Flags |= 0x100; }
};

class GFxPlaceObjectBase
{
public:
    struct UnpackedData
    {
        CharPosInfo Pos;
        void*       pEventHandlers;
        const char* Name;
        int         PlaceType;
    };
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void Unpack(UnpackedData& data);
};

struct TimelineSnapshot
{
    struct SourceTags
    {
        GFxPlaceObjectBase* pMainTag;
        GFxPlaceObjectBase* pMatrixTag;
        GFxPlaceObjectBase* pCxFormTag;
        GFxPlaceObjectBase* pFiltersTag;
        GFxPlaceObjectBase* pBlendModeTag;
        GFxPlaceObjectBase* pDepthTag;
        GFxPlaceObjectBase* pClipDepthTag;
        GFxPlaceObjectBase* pRatioTag;
        GFxPlaceObjectBase* pCharIdTag;
        GFxPlaceObjectBase* pClassNameTag;

        void Unpack(GFxPlaceObjectBase::UnpackedData& data) const;
    };
};

void TimelineSnapshot::SourceTags::Unpack(GFxPlaceObjectBase::UnpackedData& data) const
{
    pMainTag->Unpack(data);

    GFxPlaceObjectBase::UnpackedData unpackedData[9];

    size_t dataIdx;
    if (pDepthTag != pMainTag)
    {
        pDepthTag->Unpack(unpackedData[0]);
        data.Pos.Depth = unpackedData[0].Pos.Depth;
        data.Pos.SetDepthFlag();
    }
    if (pCharIdTag != pMainTag)
    {
        if (pDepthTag == pCharIdTag) dataIdx = 0;
        else { pCharIdTag->Unpack(unpackedData[1]); dataIdx = 1; }
        data.Pos.CharacterId = unpackedData[dataIdx].Pos.CharacterId;
        data.Pos.SetCharacterIdFlag();
    }
    if (pMatrixTag != pMainTag)
    {
        if (pDepthTag == pMatrixTag) dataIdx = 0;
        else if (pCharIdTag == pMatrixTag) dataIdx = 1;
        else { pMatrixTag->Unpack(unpackedData[2]); dataIdx = 2; }
        data.Pos.Matrix_1 = unpackedData[dataIdx].Pos.Matrix_1;
        data.Pos.SetMatrixFlag();
    }
    if (pClassNameTag != pMainTag)
    {
        if (pDepthTag == pClassNameTag) dataIdx = 0;
        else if (pCharIdTag == pClassNameTag) dataIdx = 1;
        else if (pMatrixTag == pClassNameTag) dataIdx = 2;
        else { pClassNameTag->Unpack(unpackedData[3]); dataIdx = 3; }
        data.Pos.ClassName = unpackedData[dataIdx].Pos.ClassName;
        data.Pos.SetClassNameFlag();
    }
    if (pCxFormTag != pMainTag)
    {
        if (pDepthTag == pCxFormTag) dataIdx = 0;
        else if (pCharIdTag == pCxFormTag) dataIdx = 1;
        else if (pMatrixTag == pCxFormTag) dataIdx = 2;
        else if (pClassNameTag == pCxFormTag) dataIdx = 3;
        else { pCxFormTag->Unpack(unpackedData[4]); dataIdx = 4; }
        data.Pos.ColorTransform = unpackedData[dataIdx].Pos.ColorTransform;
        data.Pos.SetCxFormFlag();
    }
    if (pBlendModeTag != pMainTag)
    {
        if (pDepthTag == pBlendModeTag) dataIdx = 0;
        else if (pCharIdTag == pBlendModeTag) dataIdx = 1;
        else if (pMatrixTag == pBlendModeTag) dataIdx = 2;
        else if (pClassNameTag == pBlendModeTag) dataIdx = 3;
        else if (pCxFormTag == pBlendModeTag) dataIdx = 4;
        else { pBlendModeTag->Unpack(unpackedData[5]); dataIdx = 5; }
        data.Pos.BlendMode = unpackedData[dataIdx].Pos.BlendMode;
        data.Pos.SetBlendModeFlag();
    }
    if (pClipDepthTag != pMainTag)
    {
        if (pDepthTag == pClipDepthTag) dataIdx = 0;
        else if (pCharIdTag == pClipDepthTag) dataIdx = 1;
        else if (pMatrixTag == pClipDepthTag) dataIdx = 2;
        else if (pClassNameTag == pClipDepthTag) dataIdx = 3;
        else if (pCxFormTag == pClipDepthTag) dataIdx = 4;
        else if (pBlendModeTag == pClipDepthTag) dataIdx = 5;
        else { pClipDepthTag->Unpack(unpackedData[6]); dataIdx = 6; }
        data.Pos.ClipDepth = unpackedData[dataIdx].Pos.ClipDepth;
        data.Pos.SetClipDepthFlag();
    }
    if (pRatioTag != pMainTag)
    {
        if (pDepthTag == pRatioTag) dataIdx = 0;
        else if (pCharIdTag == pRatioTag) dataIdx = 1;
        else if (pMatrixTag == pRatioTag) dataIdx = 2;
        else if (pClassNameTag == pRatioTag) dataIdx = 3;
        else if (pCxFormTag == pRatioTag) dataIdx = 4;
        else if (pBlendModeTag == pRatioTag) dataIdx = 5;
        else if (pClipDepthTag == pRatioTag) dataIdx = 6;
        else { pRatioTag->Unpack(unpackedData[7]); dataIdx = 7; }
        data.Pos.Ratio = unpackedData[dataIdx].Pos.Ratio;
        data.Pos.SetRatioFlag();
    }
    if (pFiltersTag != pMainTag)
    {
        if (pDepthTag == pFiltersTag) dataIdx = 0;
        else if (pCharIdTag == pFiltersTag) dataIdx = 1;
        else if (pMatrixTag == pFiltersTag) dataIdx = 2;
        else if (pClassNameTag == pFiltersTag) dataIdx = 3;
        else if (pCxFormTag == pFiltersTag) dataIdx = 4;
        else if (pBlendModeTag == pFiltersTag) dataIdx = 5;
        else if (pClipDepthTag == pFiltersTag) dataIdx = 6;
        else if (pRatioTag == pFiltersTag) dataIdx = 7;
        else { pFiltersTag->Unpack(unpackedData[8]); dataIdx = 8; }
        data.Pos.pFilters = unpackedData[dataIdx].Pos.pFilters;
        data.Pos.SetFiltersFlag();
    }
}

}}
}   // namespace f4m_142317d10
