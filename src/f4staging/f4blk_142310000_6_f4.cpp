// src/f4staging/f4blk_142310000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142316030
#pragma push_macro("SF_MAX_UINT")
namespace f4m_142316030 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_SpriteDef.cpp, TimelineSnapshot::ExecuteSnapshot
// src: PC_PDB_2019 0x142316030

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

class ResourceId
{
    UInt32 Id;
public:
    enum IdTypeConstants
    {
        IdType_Bit_TypeShift = 18,
        InvalidId            = (1 << IdType_Bit_TypeShift) | 0x00000
    };
    inline explicit ResourceId()                         { Id = InvalidId; }
    inline explicit ResourceId(UInt32 resId)             { Id = resId; }
    inline ResourceId(const ResourceId& src)             { Id = src.Id; }
    inline ResourceId operator = (const ResourceId& src) { Id = src.Id; return *this; }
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
    void RemoveDisplayObject(int depth, ResourceId id);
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

class DisplayList
{
public:
    enum
    {
        Flags_DeadOnArrival = 0x2,
        Flags_PlaceObject   = 0x4
    };
};

template<class T> class ListNode
{
public:
    T* pPrev;
    T* pNext;
};

template<class T> class List
{
public:
    ListNode<T> Root;
    bool IsEmpty() const { return Root.pNext == (const T*)&Root; }
    bool IsFirst(const T* p) const { return p == Root.pNext; }
    bool IsLast(const T* p) const { return p == Root.pPrev; }
    const T* GetFirst() const { return Root.pNext; }
    const T* GetNext(const T* p) const { return p->pNext; }
};

class TimelineSnapshot
{
public:
    enum PlaceType
    {
        Place_Add       = PlaceObjectTag::Place_Add,
        Place_Move      = PlaceObjectTag::Place_Move,
        Place_Replace   = PlaceObjectTag::Place_Replace,
        Place_Remove,
        Place_RemoveAndAdd,

        Place_Unknown = 255
    };
    enum FlagsType
    {
        Flags_NoReplaceAllowed = 0x1,
        Flags_DeadOnArrival    = 0x2
    };
    struct SourceTags
    {
        GFxPlaceObjectBase*         pMainTag;
        GFxPlaceObjectBase*         pMatrixTag;
        GFxPlaceObjectBase*         pCxFormTag;
        GFxPlaceObjectBase*         pFiltersTag;
        GFxPlaceObjectBase*         pBlendModeTag;
        GFxPlaceObjectBase*         pDepthTag;
        GFxPlaceObjectBase*         pClipDepthTag;
        GFxPlaceObjectBase*         pRatioTag;
        GFxPlaceObjectBase*         pCharIdTag;
        GFxPlaceObjectBase*         pClassNameTag;
        void FUN_142317d10(GFxPlaceObjectBase::UnpackedData& data) const;
        void Unpack(GFxPlaceObjectBase::UnpackedData& data) const { FUN_142317d10(data); }
    };
    struct SnapshotElement : public ListNode<SnapshotElement>
    {
        unsigned                    CreateFrame;
        int                         Depth;
        SourceTags                  Tags;
        UInt8                       PlaceType;
        UInt8                       Flags;
    };

    char                                pad0[0x48];
    List<SnapshotElement>               SnapshotList;

    void ExecuteSnapshot(DisplayObjContainer* pdispObj);
};

void TimelineSnapshot::ExecuteSnapshot(DisplayObjContainer* pdispObj)
{
    if (!SnapshotList.IsEmpty())
    {
        const TimelineSnapshot::SnapshotElement* pe;
        for(pe = SnapshotList.GetFirst(); ;
            pe = SnapshotList.GetNext(pe))
        {
            const TimelineSnapshot::SnapshotElement& e = *pe;

            // [PPS] Place_Add/Move/Replace are always PlaceObject types?

            switch(e.PlaceType)
            {
            case TimelineSnapshot::Place_Add:
                {
                    GFxPlaceObjectBase::UnpackedData data;
                    e.Tags.Unpack(data);

                    ASStringManager *psm = pdispObj->GetStringManager();
                    ASString       sname((data.Name == NULL) ? 
                        psm->CreateEmptyString() : psm->CreateString(data.Name));
                    UInt32 flags = DisplayList::Flags_PlaceObject;
                    if (e.Flags & TimelineSnapshot::Flags_DeadOnArrival)
                        flags |= DisplayList::Flags_DeadOnArrival;
                    pdispObj->AddDisplayObject(
                        data.Pos, sname, data.pEventHandlers, 0, 
                        e.CreateFrame, flags);
                }
                break;
            case TimelineSnapshot::Place_Move:
                {
                    GFxPlaceObjectBase::UnpackedData data;
                    e.Tags.Unpack(data);

                    pdispObj->MoveDisplayObject(data.Pos);
                }
                break;
            case TimelineSnapshot::Place_Replace:
                {
                    GFxPlaceObjectBase::UnpackedData data;
                    e.Tags.Unpack(data);

                    ASStringManager *psm = pdispObj->GetStringManager();
                    ASString       sname((data.Name == NULL) ? psm->CreateEmptyString() : psm->CreateString(data.Name));
                    DisplayObjectBase*  newChar;
                    pdispObj->CreateAndReplaceDisplayObject(data.Pos, sname, &newChar);
                }
                break;
            case TimelineSnapshot::Place_Remove:
                {
                    //RemoveDisplayObject(e.Depth, pos.CharacterId);
                    pdispObj->RemoveDisplayObject(e.Depth, ResourceId());  // [PPS] RemoveObjectTag/2 does not store char id
                }
                break;
            }

            if (SnapshotList.IsLast(pe))
                break;
        }
    }
}

}}
}   // namespace f4m_142316030
#pragma pop_macro("SF_MAX_UINT")

// @f4 0x142316c90
namespace f4m_142316c90 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_SpriteDef.cpp, SpriteDef::Read
// src: PC_PDB_2019 0x142316c90

namespace Scaleform { class MemoryHeap; }
extern Scaleform::MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char  UByte;
typedef unsigned short UInt16;
typedef unsigned int   UInt32;

class MemoryHeap
{
public:
    virtual ~MemoryHeap() {}
    virtual void  Slot1() {}
    virtual void  Slot2() {}
    virtual void  Slot3() {}
    virtual void  Slot4() {}
    virtual void  Slot5() {}
    virtual void  Slot6() {}
    virtual void  Slot7() {}
    virtual void  Slot8() {}
    virtual void  Slot9() {}
    virtual void* Alloc(size_t size, void* info);
    virtual void  Slot11() {}
    virtual void  Free(void* p);
};

class String
{
public:
    struct DataDesc
    {
        size_t Size;
        long   RefCount;
        char   Data[1];
    };
    String(const char* s);
    String(const String& src);
    ~String()
    {
        DataDesc* d = (DataDesc*)((UPInt)HeapTypeBits & ~(UPInt)3);
        if (_InterlockedDecrement(&d->RefCount) == 0)
            DAT_146577eb0->Free(d);
    }
    const char* ToCStr() const
    {
        return ((DataDesc*)((UPInt)HeapTypeBits & ~(UPInt)3))->Data;
    }
    UPInt HeapTypeBits;
};

struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorLH {};

template <class T, class A, class P>
class ArrayData
{
public:
    T*    Data;
    UPInt Size;
    UPInt Policy;
    void Resize(UPInt newSize);
};

template <class T, int SID, class P>
class ArrayLH
{
public:
    ArrayData<T, AllocatorLH<T, SID>, P> Data;
    UPInt GetSize() const { return Data.Size; }
    void Resize(UPInt newSize) { Data.Resize(newSize); }
};

namespace GFx {

enum TagType { Tag_EndFrame = 1 };

struct TagInfo
{
    TagType TagType;
    int     TagOffset;
    int     TagLength;
    int     TagDataOffset;
};

template<class T> class LogBase {
public:
    void LogParse(const char* pfmt, ...) const;
    void LogError(const char* pfmt, ...) const;
};

class LoadProcess;

class Stream : public LogBase<Stream>
{
public:
    char     pad0[0x29];
    UByte    UnusedBits;
    char     pad1[0x4c - 0x2a];
    unsigned Pos;
    unsigned DataSize;
    unsigned FilePos;
    char     pad2[4];
    UByte*   pBuffer;

    void Align() { UnusedBits = 0; }
private:
    bool PopulateBuffer(int size);
public:
    bool EnsureBufferSize(int size)
    {
        Align();
        if (((int)DataSize - (int)Pos) < size)
            return PopulateBuffer(size);
        return true;
    }
    UInt16 ReadU16()
    {
        EnsureBufferSize(sizeof(UInt16));
        UInt16 val = (UInt16(pBuffer[Pos])) | (UInt16(pBuffer[Pos + 1] << 8));
        Pos += sizeof(UInt16);
        return val;
    }
    int Tell() { return FilePos - DataSize + Pos; }
    int GetTagEndPosition();
    TagType OpenTag(TagInfo* ptagInfo);
    void CloseTag();
};

class ResourceId
{
    UInt32 Id;
public:
    ResourceId(const ResourceId& s) { Id = s.Id; }
    unsigned GetIdIndex() const { return Id & 0xFFFF; }
};

class ProgressHandler
{
public:
    struct TagInfo
    {
        String  FileUrl;
        int     TagType;
        int     TagOffset;
        int     TagLength;
        int     TagDataOffset;
        TagInfo(const String& fileUrl, int tagType, int tagOffset, int tagLength, int tagDataOffset)
            : FileUrl(fileUrl), TagType(tagType), TagOffset(tagOffset),
              TagLength(tagLength), TagDataOffset(tagDataOffset) {}
    };
    virtual ~ProgressHandler();
    virtual void ProgressUpdate(const void* info);
    virtual void LoadTagUpdate(const TagInfo& info, bool calledFromDefSprite);
};

template<class C> class Ptr
{
public:
    C* pObject;
    C* operator -> () const { return pObject; }
    operator C* () const { return pObject; }
};

struct LoadStates
{
    char pad[0x28];
    Ptr<ProgressHandler> pProgressHandler;
};

struct LoadTaskData
{
    char   pad[0x48];
    String FileURL;
    const char* GetFileURL() const { return FileURL.ToCStr(); }
};

typedef void (*TagLoaderFunctionType)(LoadProcess* p, const TagInfo& tagInfo);

extern TagLoaderFunctionType DAT_143867cf0[];
extern TagLoaderFunctionType DAT_143867fd0[];

enum { Tag_SWF_TagTableEnd = 92, Tag_GFX_TagTableBegin = 1000, Tag_GFX_TagTableEnd = 1010 };

class TimelineIODef;
class SpriteDef;

class LoadProcess
{
public:
    enum LoadStateType { LS_LoadingRoot = 0, LS_LoadingSprite = 1 };
    char     pad0[0x18];
    LoadStates* pLoadStates;
    char     pad1[0x38 - 0x20];
    LoadTaskData* pLoadData;
    char     pad2[0x50 - 0x40];
    char     ProcessInfoStream[0x3b8 - 0x50];
    LoadStateType LoadState;
    char     pad3[4];
    TimelineIODef* pTimelineDef;
    ArrayLH<void*, 32, ArrayDefaultPolicy> FrameTagsA[2];
    ArrayLH<void*, 32, ArrayDefaultPolicy> InitActionTags;
    char     pad4[0x418 - 0x410];
    Stream*  pAltStream;

    Stream* GetStream() { return !pAltStream ? reinterpret_cast<Stream*>(ProcessInfoStream) : pAltStream; }
    const char* GetFileURL() const { return pLoadData->GetFileURL(); }
    void EnterSpriteDef(TimelineIODef* psprite)
    {
        LoadState    = LS_LoadingSprite;
        pTimelineDef = psprite;
    }
    void LeaveSpriteDef()
    {
        LoadState    = LS_LoadingRoot;
        pTimelineDef = 0;
    }
    bool FrameTagsAvailable() const
    {
        return (FrameTagsA[LoadState].GetSize() > 0) ||
               ((LoadState == LS_LoadingRoot) && (InitActionTags.GetSize() > 0));
    }
    void CommitFrameTags();
    void ReportProgress(const String& fileURL, const TagInfo& tagInfo, bool calledFromDefSprite)
    {
        if (pLoadStates->pProgressHandler)
            pLoadStates->pProgressHandler->LoadTagUpdate(
                ProgressHandler::TagInfo(fileURL,tagInfo.TagType,tagInfo.TagOffset,
                                         tagInfo.TagLength, tagInfo.TagDataOffset),
                calledFromDefSprite);
    }
    typedef TagLoaderFunctionType LoaderFunction;
    static bool GetTagLoader(unsigned tagType, LoaderFunction* plf)
    {
        if (tagType < Tag_SWF_TagTableEnd)
            *plf = DAT_143867cf0[tagType];
        else if ((tagType >= Tag_GFX_TagTableBegin) && (tagType < Tag_GFX_TagTableEnd))
            *plf = DAT_143867fd0[tagType - Tag_GFX_TagTableBegin];
        else
            *plf = 0;
        return (*plf) ? 1 : 0;
    }
};

class TimelineDef
{
public:
    struct Frame { char pad[0x108]; };
};

class SpriteDef
{
public:
    char pad0[0x30];
    int  FrameCount;
    int  LoadingFrame;
    ArrayLH<TimelineDef::Frame, 264, ArrayDefaultPolicy> Playlist;
    void Read(LoadProcess* p, ResourceId charId);
};

void SpriteDef::Read(LoadProcess* p, ResourceId charId)
{
    Stream*  pin     = p->GetStream();
    UInt32      tagEnd = pin->GetTagEndPosition();

    p->EnterSpriteDef((TimelineIODef*)this);

    FrameCount = pin->ReadU16();
    if (FrameCount < 1)
        FrameCount = 1;
    Playlist.Resize(FrameCount);

    pin->LogParse("  frames = %d\n", FrameCount);

    LoadingFrame = 0;

    while ((UInt32) pin->Tell() < tagEnd)
    {
        TagInfo  tagInfo;
        TagType  tagType = pin->OpenTag(&tagInfo);
        LoadProcess::LoaderFunction lf = 0;

        p->ReportProgress(p->GetFileURL(), tagInfo, true);

        if (tagType == Tag_EndFrame)
        {
            if (LoadingFrame == (int)Playlist.GetSize())
            {
                Playlist.Resize(Playlist.GetSize()+1);
                pin->LogError("An extra frame is found for sprite id = %d, framecnt = %d, actual frames = %d",
                    (int)charId.GetIdIndex(), (int)FrameCount, (int)LoadingFrame+1);
            }

            p->CommitFrameTags();

            pin->LogParse("  ShowFrame (sprite, char id = %d)\n", charId.GetIdIndex());
            LoadingFrame++;
        }
        else if (LoadProcess::GetTagLoader(tagType, &lf))
        {
            (*lf)(p, tagInfo);
        }
        else
        {
            pin->LogParse("*** no tag loader for type %d\n", tagType);
        }

        pin->CloseTag();
    }

    if (p->FrameTagsAvailable())
    {
        if (LoadingFrame == (int)Playlist.GetSize())
        {
            Playlist.Resize(Playlist.GetSize()+1);
            pin->LogError("An extra frame is found for sprite id = %d, framecnt = %d, actual frames = %d",
                          (int)charId.GetIdIndex(), (int)FrameCount, (int)LoadingFrame+1);
        }

        p->CommitFrameTags();
    }

    p->LeaveSpriteDef();

    pin->LogParse("  -- sprite END, char id = %d --\n", charId.GetIdIndex());
}

}}
}   // namespace f4m_142316c90
