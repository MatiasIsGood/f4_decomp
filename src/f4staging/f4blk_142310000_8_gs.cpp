// src/f4staging/f4blk_142310000_8_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x142318430
namespace f4m_142318430 {
extern const __m128 DAT_142c68f30;
extern const __m128 DAT_142c4c7e0;

namespace Scaleform
{
struct ArrayDefaultPolicy;
template <class T, int Stat, class Policy>
class ArrayLH;

// src: PC_PDB_2019 0x14210ec90
class RefCountVImpl
{
public:
    void Release();
};

namespace Render
{
// src: PC_PDB_2019 0x1421ad990
class Cxform
{
public:
    Cxform();

private:
    float M[2][4];
};

// src: reasoned from the two rows of the default transform
struct Matrix2F
{
    __m128 Row0;
    __m128 Row1;
};
}

namespace GFx
{
class SwfEvent;
class DisplayObjContainer;
class TimelineSnapshot;
struct CharPosInfoFlags;

namespace ActionPriority
{
enum Priority : int;
}

// src: reasoned from the placement action selected by the tag
enum PlaceActionType : int;

typedef ArrayLH<SwfEvent*, 260, ArrayDefaultPolicy> SwfEventArray;

// src: reasoned from the cached handlers in the tag data
#pragma pack(push, 1)
struct PlaceObject2EventData
{
    enum
    {
        HasEventHandlers = 0x80
    };

    unsigned char Flags;
    SwfEventArray* EventHandlers;
};
#pragma pack(pop)

// src: PC_PDB_2019 0x142314750
class GFxPlaceObjectBase
{
public:
    struct UnpackedData
    {
        // src: reasoned from the placement attributes and their default values
        Render::Cxform ColorTransform;
        Render::Matrix2F Matrix;
        RefCountVImpl* Filters;
        float Ratio;
        unsigned Depth;
        unsigned CharacterId;
        const char* Name;
        unsigned Flags;
        unsigned char BlendMode;
        bool Visible;
        const char* ClassName;
        SwfEventArray* EventHandlers;
        uint32_t BackgroundColor;
        PlaceActionType PlaceType;
        unsigned ClipDepth;

        UnpackedData()
        {
            Filters = 0;
            CharacterId = 0x40000;
            Matrix.Row0 = DAT_142c68f30;
            Matrix.Row1 = DAT_142c4c7e0;
            Ratio = 0.0f;
            Flags = 0;
            Depth = 0;
            BlendMode = 0;
            Visible = true;
            Name = 0;
        }
    };

    virtual ~GFxPlaceObjectBase();
    virtual void Execute(DisplayObjContainer* container) = 0;
    virtual void ExecuteWithPriority(DisplayObjContainer* container, ActionPriority::Priority priority) = 0;
    virtual void Trace(const char* prefix) = 0;
    virtual bool IsInitImportActionsTag() const = 0;
    virtual bool IsRemoveTag() const = 0;
    virtual void AddToTimelineSnapshot(TimelineSnapshot* snapshot, unsigned frame) = 0;
    virtual CharPosInfoFlags GetFlags() const = 0;
    virtual void Unpack(UnpackedData& data) = 0;
    virtual SwfEventArray* UnpackEventHandlers();
};

// src: PC_PDB_2019 0x142318430
class PlaceObject2Tag : public GFxPlaceObjectBase
{
public:
    virtual SwfEventArray* UnpackEventHandlers();

private:
    unsigned char pData[1];
};

// src: PC_PDB_2019 0x142318430
SwfEventArray* PlaceObject2Tag::UnpackEventHandlers()
{
    const PlaceObject2EventData& eventData = *reinterpret_cast<const PlaceObject2EventData*>(pData);
    SwfEventArray* handlers = 0;
    if (eventData.Flags & PlaceObject2EventData::HasEventHandlers)
    {
        handlers = eventData.EventHandlers;
        if (!handlers)
        {
            UnpackedData data;
            Unpack(data);
            RefCountVImpl* filters = data.Filters;
            handlers = data.EventHandlers;
            if (filters)
                filters->Release();
        }
    }
    return handlers;
}
}
}
}   // namespace f4m_142318430

// @f4 0x142318510
namespace f4m_142318510 {
extern const __m128 DAT_142c68f30;
extern const __m128 DAT_142c4c7e0;

namespace Scaleform
{
struct ArrayDefaultPolicy;
template <class T, int Stat, class Policy>
class ArrayLH;

// src: PC_PDB_2019 0x14210ec90
class RefCountVImpl
{
public:
    void Release();
};

namespace Render
{
// src: PC_PDB_2019 0x1421ad990
class Cxform
{
public:
    Cxform();

private:
    float M[2][4];
};

// src: reasoned from the two rows of the default transform
struct Matrix2F
{
    __m128 Row0;
    __m128 Row1;
};
}

namespace GFx
{
class SwfEvent;
class DisplayObjContainer;
class TimelineSnapshot;
struct CharPosInfoFlags;

namespace ActionPriority
{
enum Priority : int;
}

// src: reasoned from the placement action selected by the tag
enum PlaceActionType : int;

typedef ArrayLH<SwfEvent*, 260, ArrayDefaultPolicy> SwfEventArray;

// src: reasoned from the cached handlers in the tag data
#pragma pack(push, 1)
struct PlaceObject3EventData
{
    enum
    {
        HasEventHandlers = 0x80
    };

    unsigned char Flags;
    SwfEventArray* EventHandlers;
};
#pragma pack(pop)

// src: PC_PDB_2019 0x142314750
class GFxPlaceObjectBase
{
public:
    struct UnpackedData
    {
        // src: reasoned from the placement attributes and their default values
        Render::Cxform ColorTransform;
        Render::Matrix2F Matrix;
        RefCountVImpl* Filters;
        float Ratio;
        unsigned Depth;
        unsigned CharacterId;
        const char* Name;
        unsigned Flags;
        unsigned char BlendMode;
        bool Visible;
        const char* ClassName;
        SwfEventArray* EventHandlers;
        uint32_t BackgroundColor;
        PlaceActionType PlaceType;
        unsigned ClipDepth;

        UnpackedData()
        {
            Filters = 0;
            CharacterId = 0x40000;
            Matrix.Row0 = DAT_142c68f30;
            Matrix.Row1 = DAT_142c4c7e0;
            Ratio = 0.0f;
            Flags = 0;
            Depth = 0;
            BlendMode = 0;
            Visible = true;
            Name = 0;
        }
    };

    virtual ~GFxPlaceObjectBase();
    virtual void Execute(DisplayObjContainer* container) = 0;
    virtual void ExecuteWithPriority(DisplayObjContainer* container, ActionPriority::Priority priority) = 0;
    virtual void Trace(const char* prefix) = 0;
    virtual bool IsInitImportActionsTag() const = 0;
    virtual bool IsRemoveTag() const = 0;
    virtual void AddToTimelineSnapshot(TimelineSnapshot* snapshot, unsigned frame) = 0;
    virtual CharPosInfoFlags GetFlags() const = 0;
    virtual void Unpack(UnpackedData& data) = 0;
    virtual SwfEventArray* UnpackEventHandlers();
};

// src: PC_PDB_2019 0x142318510
class PlaceObject3Tag : public GFxPlaceObjectBase
{
public:
    virtual SwfEventArray* UnpackEventHandlers();

private:
    unsigned char pData[1];
};

// src: PC_PDB_2019 0x142318510
SwfEventArray* PlaceObject3Tag::UnpackEventHandlers()
{
    const PlaceObject3EventData& eventData = *reinterpret_cast<const PlaceObject3EventData*>(pData);
    SwfEventArray* handlers = 0;
    if (eventData.Flags & PlaceObject3EventData::HasEventHandlers)
    {
        handlers = eventData.EventHandlers;
        if (!handlers)
        {
            UnpackedData data;
            Unpack(data);
            RefCountVImpl* filters = data.Filters;
            handlers = data.EventHandlers;
            if (filters)
                filters->Release();
        }
    }
    return handlers;
}
}
}
}   // namespace f4m_142318510
