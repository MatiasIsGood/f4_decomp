// src/f4staging/f4blk_142260000_b_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x14226b0c0
namespace f4m_14226b0c0 {
namespace Scaleform {

template <class T>
class Ptr {
public:
    Ptr() : pObject(0) {}
    explicit Ptr(T* object)
    {
        if (object)
            object->AddRef();
        pObject = object;
    }

private:
    T* pObject;
};

namespace Render {

template <class T>
class Rect;

template <>
class Rect<float> {
public:
    Rect()
    {
        _mm_store_ps(Coordinates, _mm_setzero_ps());
    }

    Rect(const Rect& other)
    {
        Coordinates[Left] = other.Coordinates[Left];
        Coordinates[Top] = other.Coordinates[Top];
        Coordinates[Right] = other.Coordinates[Right];
        Coordinates[Bottom] = other.Coordinates[Bottom];
    }

private:
    enum { Left, Top, Right, Bottom, CoordinateCount };
    __declspec(align(16)) float Coordinates[CoordinateCount];
};

} // namespace Render

namespace GFx {

class ASMovieRootBase;
class CharacterHandle;
class DrawingContext;
class InteractiveObject;
class MovieDefImpl;
class ResourceKey;

class ResourceId {
public:
    ResourceId(const ResourceId& other) : Id(other.Id) {}

private:
    unsigned long Id;
};

class Resource {
public:
    void AddRef();
    virtual ~Resource();
    virtual ResourceKey GetKey();
    virtual unsigned GetResourceTypeCode() const;

    // src: resource type mask and sprite definition type
    enum {
        ResourceTypeMask = 0xFF00,
        ResourceTypeSprite = 0x8400
    };

private:
    unsigned long RefCount;
    void* pLib;
};

class CharacterDef : public Resource {
private:
    unsigned long Id;
};

class TimelineDef : public CharacterDef {};

// Partial declarations for the Scaleform types used by the constructor.
class SpriteDef : public TimelineDef {
public:
    Render::Rect<float> GetScale9Grid() const
    {
        return pScale9Grid ? *pScale9Grid : Render::Rect<float>();
    }

private:
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    Render::Rect<float>* pScale9Grid; // src: SpriteDef::GetScale9Grid
};

class DisplayObjectBase {
protected:
    const void* pVTable;
    long RefCount;
    void* pWeakProxy;
    const void* pSecondaryVTable;
    ASMovieRootBase* pASRoot; // src: ActionScript root supplied to the constructor

private:
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned short : 16;

protected:
    unsigned short BaseFlags; // src: DisplayObjectBase::SetSpriteFlag
    unsigned : 32;
};

class DisplayObject : public DisplayObjectBase {
private:
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
};

class InteractiveObject : public DisplayObject {
public:
    MovieDefImpl* GetResourceMovieDef() const
    {
        typedef MovieDefImpl* (*GetMovieDef)(const InteractiveObject*);
        enum { ResourceMovieDefSlot = 66 };
        const void* const* methods = static_cast<const void* const*>(pVTable);
        return reinterpret_cast<GetMovieDef>(methods[ResourceMovieDefSlot])(this);
    }

private:
    InteractiveObject* pPlayNext;
    InteractiveObject* pPlayPrev;
    union {
        InteractiveObject* pPlayNextOpt;
        InteractiveObject* pNextUnloaded;
    };
    InteractiveObject* pPlayPrevOpt;
    MovieDefImpl* pDefImpl;
    unsigned long Flags;
    short TabIndex;
    unsigned short FocusGroupMask;
    unsigned char RollOverCnt;
    void (*pDisplayCallback)();
    void* DisplayCallbackUserPtr;
};

class DisplayObjContainer : public InteractiveObject {
public:
    DisplayObjContainer(MovieDefImpl* pdefImpl, ASMovieRootBase* pr,
                        InteractiveObject* pparent, ResourceId id);

protected:
    void AssignRootNode(bool hasDifferentMovieDef);

private:
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
};

// src: Sprite primary and secondary dispatch tables
extern const void* const DAT_142edf5a0;
extern const void* const DAT_142edf9a8;

class Sprite : public DisplayObjContainer {
public:
    Sprite(TimelineDef* pdef, MovieDefImpl* pdefImpl, ASMovieRootBase* pr,
           InteractiveObject* pparent, ResourceId id, bool loadedSeparately);

private:
    // src: sprite flag setters and Scale9Grid initialization
    enum {
        FlagUpdateFrame = 0x01,
        FlagHasLooped = 0x02,
        FlagLoadedSeparately = 0x10,
        FlagPaused = 0x20,
        FlagHasScale9Grid = 0x40,
        BaseFlagSprite = 0x400
    };

    void SetUpdateFrame(bool value)
    {
        Flags = static_cast<unsigned char>(value ? Flags | FlagUpdateFrame : Flags & ~FlagUpdateFrame);
    }

    void SetHasLoopedPriv(bool value)
    {
        Flags = static_cast<unsigned char>(value ? Flags | FlagHasLooped : Flags & ~FlagHasLooped);
    }

    void SetPause(bool value)
    {
        Flags = static_cast<unsigned char>(value ? Flags | FlagPaused : Flags & ~FlagPaused);
    }

    void SetLoadedSeparately(bool value)
    {
        Flags = static_cast<unsigned char>(value ? Flags | FlagLoadedSeparately : Flags & ~FlagLoadedSeparately);
    }

    // Install the sprite dispatch tables before retaining its timeline.
    TimelineDef* InstallSpriteTables(TimelineDef* definition)
    {
        pVTable = &DAT_142edf5a0;
        pSecondaryVTable = &DAT_142edf9a8;
        return definition;
    }

    Ptr<TimelineDef> pDef;
    unsigned PlayStatePriv;
    unsigned CurrentFrame;
    Ptr<DrawingContext> pDrawingAPI;
    Ptr<CharacterHandle> pHitAreaHandle;
    Sprite* pHitAreaHolder;
    unsigned char Flags;
    unsigned char FocusEnabled;
    unsigned MouseStatePriv;
};

// src: DisplayObjContainer::SetScale9Grid
void FUN_14220a9d0(DisplayObjContainer* sprite, const Render::Rect<float>& grid);

// src: PC_PDB_2019 0x14226b0c0
Sprite::Sprite(TimelineDef* pdef, MovieDefImpl* pdefImpl, ASMovieRootBase* pr,
               InteractiveObject* pparent, ResourceId id, bool loadedSeparately)
    : DisplayObjContainer(pdefImpl, pr, pparent, id),
      pDef(InstallSpriteTables(pdef)),
      PlayStatePriv(0),
      CurrentFrame(0),
      pDrawingAPI(),
      pHitAreaHandle(),
      pHitAreaHolder(0),
      Flags(0),
      FocusEnabled(0),
      MouseStatePriv(0)
{
    pASRoot = pr;
    if ((pdef->GetResourceTypeCode() & Resource::ResourceTypeMask) == Resource::ResourceTypeSprite) {
        Render::Rect<float> grid(static_cast<SpriteDef*>(pdef)->GetScale9Grid());
        FUN_14220a9d0(this, grid);
        Flags |= FlagHasScale9Grid;
    }

    BaseFlags |= BaseFlagSprite;
    SetUpdateFrame(true);
    SetHasLoopedPriv(false);
    SetPause(false);
    SetLoadedSeparately(loadedSeparately);

    const bool hasDifferentMovieDef =
        pparent && !loadedSeparately && pparent->GetResourceMovieDef() != pdefImpl;
    if (hasDifferentMovieDef || loadedSeparately)
        AssignRootNode(hasDifferentMovieDef);
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14226b0c0

// @f4 0x14226bdb0
namespace f4m_14226bdb0 {
// src: PC_PDB_2019 0x14226bdb0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, operator->, conversion)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (members)
        template <class T>
        class RectData
        {
        public:
            T x1;
            T y1;
            T x2;
            T y2;
        };

        // src: PDB 1.10.155 (members; 16-byte alignment as the library declares it)
        template <>
        class RectData<float>
        {
        public:
            __declspec(align(16)) float x1;
            float y1;
            float x2;
            float y2;
        };

        // src: PDB 1.10.155 (base, NoInitType, constructors, operator=, SetRect, IsEmpty, UnionRect, Union, Intersect)
        template <class T>
        class Rect : public RectData<T>
        {
        public:
            enum NoInitType
            {
                NoInit
            };

            Rect() { SetRect(0, 0, 0, 0); }
            Rect(NoInitType) {}
            Rect(const Rect& other) { SetRect(other); }
            Rect(T left, T top, T right, T bottom) { SetRect(left, top, right, bottom); }

            const Rect& operator=(const Rect& other)
            {
                SetRect(other);
                return *this;
            }

            void SetRect(T left, T top, T right, T bottom)
            {
                this->x1 = left;
                this->y1 = top;
                this->x2 = right;
                this->y2 = bottom;
            }
            void SetRect(const Rect& other) { SetRect(other.x1, other.y1, other.x2, other.y2); }

            bool IsEmpty() const { return (this->x1 >= this->x2) || (this->y1 >= this->y2); }

            void UnionRect(Rect* pdest, const Rect& r) const
            {
                pdest->x1 = (this->x1 > r.x1) ? r.x1 : this->x1;
                pdest->x2 = (this->x2 > r.x2) ? this->x2 : r.x2;
                pdest->y1 = (this->y1 > r.y1) ? r.y1 : this->y1;
                pdest->y2 = (this->y2 > r.y2) ? this->y2 : r.y2;
            }
            Rect& Union(T left, T top, T right, T bottom)
            {
                Rect ur;
                UnionRect(&ur, Rect(left, top, right, bottom));
                SetRect(ur);
                return *this;
            }
            Rect& Union(const Rect& r) { return Union(r.x1, r.y1, r.x2, r.y2); }

            Rect& Intersect(T left, T top, T right, T bottom);
            Rect& Intersect(const Rect& r) { return Intersect(r.x1, r.y1, r.x2, r.y2); }
        };

        template <class T> class Matrix2x4;

        // src: PDB 1.10.155 (EncloseTransform)
        template <>
        class Matrix2x4<float>
        {
        public:
            void EncloseTransform(Rect<float>* pr, const Rect<float>& r) const;

            Rect<float> EncloseTransform(const Rect<float>& r) const
            {
                Rect<float> bounds(Rect<float>::NoInit);
                EncloseTransform(&bounds, r);
                return bounds;
            }
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (ComputeBound)
        class DrawingContext
        {
        public:
            void ComputeBound(Render::Rect<float>* pRect) const;
        };

        // src: PDB 1.10.155 (GetBounds)
        class DisplayList
        {
        public:
            Render::Rect<float> GetBounds(const Render::Matrix2x4<float>& transform) const;

            uint8_t unknown000[0x30];
        };

        // src: PDB 1.10.155 (slot 0, members, ScrollRectInfo, HasScrollRect, GetScrollRect)
        class DisplayObject
        {
        public:
            struct ScrollRectInfo
            {
                Render::Rect<double> Rectangle;
            };

            virtual ~DisplayObject();

            bool HasScrollRect() const { return pScrollRect != 0; }
            const Render::Rect<double>* GetScrollRect() const { return (pScrollRect) ? &pScrollRect->Rectangle : 0; }

            uint8_t unknown008[0x78];
            ScrollRectInfo* pScrollRect;
            uint8_t unknown088[0x8];
        };

        // src: PDB 1.10.155 (base, layout)
        class InteractiveObject : public DisplayObject
        {
        public:
            uint8_t unknown090[0x48];
        };

        // src: PDB 1.10.155 (base, members, GetBounds)
        class DisplayObjContainer : public InteractiveObject
        {
        public:
            virtual Render::Rect<float> GetBounds(const Render::Matrix2x4<float>& t) const { return mDisplayList.GetBounds(t); }

            DisplayList mDisplayList;
            uint8_t unknown108[0x8];
        };

        // src: PDB 1.10.155 (base, member, GetBounds)
        class Sprite : public DisplayObjContainer
        {
        public:
            virtual Render::Rect<float> GetBounds(const Render::Matrix2x4<float>& transform) const;

            uint8_t unknown110[0x10];
            Ptr<DrawingContext> pDrawingAPI;
        };

        Render::Rect<float> Sprite::GetBounds(const Render::Matrix2x4<float>& transform) const
        {
            Render::Rect<float> r = DisplayObjContainer::GetBounds(transform);

            // the sprite's own drawing adds to the children's bounds
            if (pDrawingAPI)
            {
                Render::Rect<float> drawn;
                pDrawingAPI->ComputeBound(&drawn);
                if (!drawn.IsEmpty())
                {
                    drawn = transform.EncloseTransform(drawn);
                    if (!r.IsEmpty())
                    {
                        r.Union(drawn);
                    }
                    else
                    {
                        r = drawn;
                    }
                }
            }

            // a scroll rectangle clips them
            if (HasScrollRect())
            {
                const Render::Rect<double>& scroll = *GetScrollRect();
                Render::Rect<float> scrollRect(float(scroll.x1), float(scroll.y1), float(scroll.x2), float(scroll.y2));
                r.Intersect(transform.EncloseTransform(scrollRect));
            }
            return r;
        }
    }
}
}   // namespace f4m_14226bdb0
