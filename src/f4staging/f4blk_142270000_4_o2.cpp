// src/f4staging/f4blk_142270000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422742c0
namespace f4m_1422742c0 {
namespace Scaleform {
namespace Render {

// Rectangle corners: (x1, y1) is the upper-left, (x2, y2) the lower-right one.
template <class T>
class RectData
{
public:
    T   x1;
    T   y1;
    T   x2;
    T   y2;

    RectData() : x1(0), y1(0), x2(0), y2(0) {}
};

template <class T>
class Rect : public RectData<T>
{
public:
    Rect() {}

    Rect(const RectData<T>& r)
    {
        x1 = r.x1;
        x2 = r.x2;
        y1 = r.y1;
        y2 = r.y2;
    }

    Rect<T>& operator=(const Rect<T>& r)
    {
        x1 = r.x1;
        y1 = r.y1;
        x2 = r.x2;
        y2 = r.y2;
        return *this;
    }

    // True when both corners are the same point, so the rectangle covers nothing.
    bool IsDegenerate() const
    {
        return x2 == x1 && y2 == y1;
    }

    // Smallest rectangle holding both this one and r.
    Rect<T> Union(const Rect<T>& r) const
    {
        Rect<T> u;
        u.x1 = x1 > r.x1 ? r.x1 : x1;
        u.x2 = x2 > r.x2 ? x2 : r.x2;
        u.y1 = y1 > r.y1 ? r.y1 : y1;
        u.y2 = y2 > r.y2 ? y2 : r.y2;
        return u;
    }
};

// Affine 2x4 matrix, two rows of four.
template <class T>
class Matrix2x4Data
{
public:
    T   M[2][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};

} // namespace Render
} // namespace Scaleform

namespace Scaleform {
namespace GFx {

class ButtonRecord
{
public:
    enum MouseStateType
    {
        MouseState_Up = 0,
        MouseState_Down = 1,
        MouseState_Over = 2
    };
};

// The interactive object a button derives from; its own members are not needed here.
class InteractiveObject
{
public:
    virtual ~InteractiveObject();

private:
    char    Reserved[0xD8];
};

// One entry of a state's record list: the record drawn, in the order the state lists them.
class ButtonStateRecord
{
public:
    ButtonRecord*   pRecord;
    ButtonRecord*   pReserved;
};

class Button : public InteractiveObject
{
public:
    // The records drawn for one mouse state.
    class StateCharacters
    {
    public:
        void*               pUnused;
        ButtonStateRecord*  pRecords;
        uintptr_t           NumRecords;
        uintptr_t           Reserved;
    };

    virtual Scaleform::Render::Rect<float> GetRectBounds(
        const Scaleform::Render::Matrix2x4<float>& transform) const;

    // Bounds of one record, in the coordinate space the transform maps into.
    Scaleform::Render::RectData<float> FUN_1422740f0(
        const Scaleform::Render::Matrix2x4<float>& transform, ButtonRecord* precord) const;

private:
    StateCharacters             States[4];      // Up, Over, Down and the last state
    int                         LastMouseFlags;
    int                         mMouseFlags;
    ButtonRecord::MouseStateType MouseState;
};

// src: PC_PDB_2019 0x1422742c0
Scaleform::Render::Rect<float> Button::GetRectBounds(
    const Scaleform::Render::Matrix2x4<float>& transform) const
{
    bool                            haveBounds = false;
    Scaleform::Render::Rect<float>  bounds;

    // The state characters are kept in the order Up, Over, Down.
    int state = 0;
    switch (MouseState)
    {
    case ButtonRecord::MouseState_Up:
        state = 0;
        break;
    case ButtonRecord::MouseState_Down:
        state = 2;
        break;
    case ButtonRecord::MouseState_Over:
        state = 1;
        break;
    }

    for (uintptr_t i = 0; i < States[state].NumRecords; i++)
    {
        ButtonRecord* const precord = States[state].pRecords[i].pRecord;

        Scaleform::Render::Rect<float> r = FUN_1422740f0(transform, precord);
        if (r.IsDegenerate())
            continue;

        if (!haveBounds)
        {
            bounds = r;
            haveBounds = true;
        }
        else
            bounds = bounds.Union(r);
    }

    return bounds;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422742c0

// @f4 0x142274480
namespace f4m_142274480 {
// src: PC_PDB_2019 0x142274480 (function name, class names)
// src: PDB 1.10.155 (members, parameter names, layouts, base classes, enums, virtual slots)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (members)
        template <class Coord>
        class Point
        {
        public:
            void SetPoint(Coord newX, Coord newY)
            {
                x = newX;
                y = newY;
            }
            void SetPoint(const Point<Coord>& other) { SetPoint(other.x, other.y); }
            const Point<Coord>& operator=(const Point<Coord>& other)
            {
                SetPoint(other);
                return *this;
            }

            Coord x;
            Coord y;
        };

        class TreeContainer;

        // src: PDB 1.10.155 (template only; declared, not used here)
        template <class Coord>
        class Matrix2x4;
    }

    // src: PDB 1.10.155 (member, conversion)
    template <class Pointee>
    class Ptr
    {
    public:
        operator Pointee*() const { return pObject; }

        Pointee* pObject;
    };

    // src: PDB 1.10.155 (members of the array data, GetSize, operator[])
    template <class Elem>
    class ArrayLH
    {
    public:
        size_t GetSize() const { return Size; }
        const Elem& operator[](size_t index) const { return Data[index]; }

        Elem* Data;
        size_t Size;
        size_t Policy;
    };

    namespace GFx
    {
        class MovieImpl;
        class InteractiveObject;
        class DisplayObject;
        class ButtonRecord;
        class ButtonDef;

        // src: PDB 1.10.155 (member, GetMovieImpl)
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
        };

        // src: PDB 1.10.155 (members, enums, virtual slots 59, 63 and 64; the rest are unnamed placeholders)
        class DisplayObjectBase
        {
        public:
            enum TopMostResult
            {
                TopMost_Found = 1,
                TopMost_FoundNothing = 2,
                TopMost_Continue = 3
            };

            enum HitTestMask
            {
                HitTest_TestShape = 1,
                HitTest_IgnoreInvisible = 2
            };

            struct TopMostDescr
            {
                InteractiveObject* pResult;
                Render::Point<float> LocalPt;
                const InteractiveObject* pIgnoreMC;
                const DisplayObject* pHitArea;
                unsigned int ControllerIdx;
                bool TestAll;
            };

            virtual ~DisplayObjectBase();
            virtual void unknownSlot008();
            virtual void unknownSlot010();
            virtual void unknownSlot018();
            virtual void unknownSlot020();
            virtual void unknownSlot028();
            virtual void unknownSlot030();
            virtual void unknownSlot038();
            virtual void unknownSlot040();
            virtual void unknownSlot048();
            virtual void unknownSlot050();
            virtual void unknownSlot058();
            virtual void unknownSlot060();
            virtual void unknownSlot068();
            virtual void unknownSlot070();
            virtual void unknownSlot078();
            virtual void unknownSlot080();
            virtual void unknownSlot088();
            virtual void unknownSlot090();
            virtual void unknownSlot098();
            virtual void unknownSlot0a0();
            virtual void unknownSlot0a8();
            virtual void unknownSlot0b0();
            virtual void unknownSlot0b8();
            virtual void unknownSlot0c0();
            virtual void unknownSlot0c8();
            virtual void unknownSlot0d0();
            virtual void unknownSlot0d8();
            virtual void unknownSlot0e0();
            virtual void unknownSlot0e8();
            virtual void unknownSlot0f0();
            virtual void unknownSlot0f8();
            virtual void unknownSlot100();
            virtual void unknownSlot108();
            virtual void unknownSlot110();
            virtual void unknownSlot118();
            virtual void unknownSlot120();
            virtual void unknownSlot128();
            virtual void unknownSlot130();
            virtual void unknownSlot138();
            virtual void unknownSlot140();
            virtual void unknownSlot148();
            virtual void unknownSlot150();
            virtual void unknownSlot158();
            virtual void unknownSlot160();
            virtual void unknownSlot168();
            virtual void unknownSlot170();
            virtual void unknownSlot178();
            virtual void unknownSlot180();
            virtual void unknownSlot188();
            virtual void unknownSlot190();
            virtual void unknownSlot198();
            virtual void unknownSlot1a0();
            virtual void unknownSlot1a8();
            virtual void unknownSlot1b0();
            virtual void unknownSlot1b8();
            virtual void unknownSlot1c0();
            virtual void unknownSlot1c8();
            virtual void unknownSlot1d0();
            virtual bool GetVisible() const;
            virtual void unknownSlot1e0();
            virtual void unknownSlot1e8();
            virtual void unknownSlot1f0();
            virtual bool PointTestLocal(const Render::Point<float>& point, unsigned char mask) const;
            virtual TopMostResult GetTopMostMouseEntity(const Render::Point<float>& pt, TopMostDescr* pdescr);

            MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }

            void TransformPointToLocal(Render::Point<float>* result, const Render::Point<float>& point, bool parentSpace = true,
                                       const Render::Matrix2x4<float>* matrix = 0) const;

            uint8_t unknown008[0x18];
            ASMovieRootBase* pASRoot;
        };

        // src: PDB 1.10.155 (base, TransformPointToLocalAndCheckBounds)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            bool TransformPointToLocalAndCheckBounds(Render::Point<float>* result, const Render::Point<float>& point,
                                                     bool parentSpace = true,
                                                     const Render::Matrix2x4<float>* matrix = 0) const;
        };

        // src: PDB 1.10.155 (base, virtual slot 85; the slots before it are unnamed placeholders)
        class InteractiveObject : public DisplayObject
        {
        public:
            virtual void unknownSlot208();
            virtual void unknownSlot210();
            virtual void unknownSlot218();
            virtual void unknownSlot220();
            virtual void unknownSlot228();
            virtual void unknownSlot230();
            virtual void unknownSlot238();
            virtual void unknownSlot240();
            virtual void unknownSlot248();
            virtual void unknownSlot250();
            virtual void unknownSlot258();
            virtual void unknownSlot260();
            virtual void unknownSlot268();
            virtual void unknownSlot270();
            virtual void unknownSlot278();
            virtual void unknownSlot280();
            virtual void unknownSlot288();
            virtual void unknownSlot290();
            virtual void unknownSlot298();
            virtual void unknownSlot2a0();
            virtual bool IsFocusAllowed(MovieImpl* movie, unsigned int controller);

            uint8_t unknown028[0xb0];
        };

        // src: PDB 1.10.155 (base, members, nested types, GetTopMostMouseEntity)
        class Button : public InteractiveObject
        {
        public:
            enum ButtonState
            {
                Up,
                Over,
                Down,
                Hit
            };

            struct CharToRec
            {
                Ptr<DisplayObjectBase> Char;
                const ButtonRecord* Record;
            };

            struct StateCharacters
            {
                Ptr<Render::TreeContainer> pRenNode;
                ArrayLH<CharToRec> Characters;
            };

            TopMostResult GetTopMostMouseEntity(const Render::Point<float>& pt, TopMostDescr* pdescr) override;

            ButtonDef* pDef;
            StateCharacters States[4];
        };

        DisplayObjectBase::TopMostResult Button::GetTopMostMouseEntity(const Render::Point<float>& pt, TopMostDescr* pdescr)
        {
            pdescr->pResult = 0;
            if (!GetVisible())
            {
                return TopMost_FoundNothing;
            }
            if (pdescr->pIgnoreMC == this)
            {
                return TopMost_FoundNothing;
            }
            if (!IsFocusAllowed(GetMovieImpl(), pdescr->ControllerIdx))
            {
                return TopMost_FoundNothing;
            }

            Render::Point<float> p;
            if (!TransformPointToLocalAndCheckBounds(&p, pt))
            {
                return TopMost_FoundNothing;
            }

            const ArrayLH<CharToRec>& hitChars = States[Hit].Characters;
            for (size_t i = 0; i < hitChars.GetSize(); ++i)
            {
                DisplayObjectBase* child = hitChars[i].Char;
                if (child)
                {
                    Render::Point<float> subp;
                    child->TransformPointToLocal(&subp, p);
                    if (child->PointTestLocal(subp, HitTest_TestShape))
                    {
                        pdescr->pResult = this;
                        return TopMost_Found;
                    }
                }
            }
            pdescr->LocalPt = p;
            return TopMost_Continue;
        }
    }
}
}   // namespace f4m_142274480

// @f4 0x1422745a0
namespace f4m_1422745a0 {
// src: PC_PDB_2019 0x1422745a0
// Scaleform::GFx::Button::GetType returns the CharacterDefType enum value 6.
int FUN_1422745a0()
{
    return 6;
}
}   // namespace f4m_1422745a0

// @f4 0x1422745b0
namespace f4m_1422745b0 {
typedef uint64_t (*Callback1R)(uint64_t);
typedef void (*Callback1V)(uint64_t);
extern void FUN_1422049c0(void);

void FUN_1422745b0(int64_t argument1)
{
  uint8_t value1;
  int64_t *value2;

  FUN_1422049c0();
  value1 = *(uint8_t *)(argument1 + 0x6d);
  if (value1 == 0) {
    return;
  }
  value2 = (int64_t *)
           ((Callback1R)(*(uint64_t *)(*(int64_t *)(argument1 + (uint64_t)value1 * 4) + 0x18)))((uint64_t)(argument1 + (uint64_t)value1 * 4));
                     ((Callback1V)(*(uint64_t *)(*value2 + 0xb0)))((uint64_t)(value2));
  return;
}
}   // namespace f4m_1422745b0

// @f4 0x1422745f0
namespace f4m_1422745f0 {
extern void FUN_1422049d0(uint64_t);
extern void FUN_1422753f0(uint64_t, uint64_t);

void FUN_1422745f0(int64_t argument1)
{
  *(uint16_t *)(argument1 + 0x6a) = *(uint16_t *)(argument1 + 0x6a) | 0x1000;
  FUN_1422753f0((uint64_t)(argument1), (uint64_t)(0));
  FUN_1422753f0((uint64_t)(argument1), (uint64_t)(1));
  FUN_1422753f0((uint64_t)(argument1), (uint64_t)(2));
  FUN_1422753f0((uint64_t)(argument1), (uint64_t)(3));
  FUN_1422049d0((uint64_t)(argument1));
  return;
}
}   // namespace f4m_1422745f0

// @f4 0x142274640
namespace f4m_142274640 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx {

enum FocusMovedType
{
    FocusMovedType_Moved = 2
};

struct Args
{
    uint64_t unknown000;
    uint32_t unknown008;
    uint8_t unknown00c;
    uint8_t unknown00d[3];
    uint8_t unknown010;
    uint8_t unknown011;
    uint8_t unknown012;
    uint8_t unknown013;
};

class Button
{
public:
    virtual void unknown000();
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
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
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
    virtual void unknown320(Args* args);
};

} }

void FUN_142274640(Scaleform::GFx::Button* object, uint32_t type, Scaleform::GFx::FocusMovedType movedType)
{
    if (movedType != Scaleform::GFx::FocusMovedType_Moved)
        return;
    Scaleform::GFx::Args args;
    args.unknown000 = 0x2000;
    args.unknown008 = 9;
    args.unknown00c = 0;
    args.unknown010 = 0;
    args.unknown011 = (uint8_t)type;
    args.unknown012 = 0;
    args.unknown013 = 0;
    object->unknown320(&args);
}
}   // namespace f4m_142274640

// @f4 0x142274850
namespace f4m_142274850 {
struct Args_142274850
{
    uint64_t unk00;               
    uint32_t unk08;               
    uint8_t unk0c;                
    uint8_t unk0d;                
    uint8_t unk0e;                
    uint8_t unk0f;                
    uint8_t unk10;                
    uint8_t index;                
    uint8_t unk12;
    uint8_t unk12_hi;               
};

struct DataTable_142274850
{
    uint64_t unk00;               
    uint64_t unk08;               
    uint8_t* entries;             
};

struct Subject_142274850
{
    virtual void unk000();
    virtual void unk008();
    virtual void unk010();
    virtual void unk018();
    virtual void unk020();
    virtual void unk028();
    virtual void unk030();
    virtual void unk038();
    virtual void unk040();
    virtual void unk048();
    virtual void unk050();
    virtual void unk058();
    virtual void unk060();
    virtual void unk068();
    virtual void unk070();
    virtual void unk078();
    virtual void unk080();
    virtual void unk088();
    virtual void unk090();
    virtual void unk098();
    virtual void unk0a0();
    virtual void unk0a8();
    virtual void unk0b0();
    virtual void unk0b8();
    virtual void unk0c0();
    virtual void unk0c8();
    virtual void unk0d0();
    virtual void unk0d8();
    virtual void unk0e0();
    virtual void unk0e8();
    virtual void unk0f0();
    virtual void unk0f8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320(Args_142274850& args);

    uint64_t unk08;               
    uint64_t unk10;               
    uint64_t unk18;               
    DataTable_142274850* table;   
};

bool FUN_142274850(Subject_142274850* subject, void*, uint32_t index)
{
    uint8_t* entries = subject->table->entries;
    uint64_t value = entries[(uint64_t)index + 0x2f54];
    value += 0x6f;
    if (entries[value * 96] != 0)
    {
        Args_142274850 args;
        args.unk00 = 0x4000;
        args.unk08 = 9;
        args.unk0c = 0;
        args.unk10 = 0;
        args.unk12 = 0x0; args.unk12_hi = 0x0;
        args.index = (uint8_t)index;
        subject->unk320(args);
    }
    return true;
}
}   // namespace f4m_142274850

// @f4 0x1422748c0
namespace f4m_1422748c0 {
// src: PC_PDB_2019 0x1422748c0 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; the gaps and virtual slots are named by offset)
namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (flag helpers of the library, three-way flags)
        template <unsigned bitPos>
        inline int G_Get3WayFlag(unsigned long value)
        {
            unsigned long v = ((value >> bitPos) & 3);
            return (v == 3) ? -1 : int(v);
        }

        template <unsigned bitPos>
        inline bool G_Is3WayFlagTrue(unsigned long value)
        {
            return G_Get3WayFlag<bitPos>(value) == 1;
        }

        // src: PDB 1.10.155 (class, members ButtonsState, PrevButtonsState)
        struct MouseState
        {
            enum
            {
                MouseButton_Left = 1
            };

            unsigned GetButtonsState() const { return ButtonsState; }
            unsigned GetPrevButtonsState() const { return PrevButtonsState; }

            unsigned char unknown000[0x30];
            unsigned ButtonsState;
            unsigned PrevButtonsState;
            unsigned char unknown038[0x18];
        };

        // src: PDB 1.10.155 (enumerations of the library)
        enum
        {
            Flag_DisableFocusRolloverBit = 28
        };

        // src: PDB 1.10.155 (class, members mMouseState, Flags)
        class MovieImpl
        {
        public:
            const MouseState* GetMouseState(unsigned mouseIndex) const
            {
                if (mouseIndex >= 1)
                    return 0;
                return &mMouseState[mouseIndex];
            }

            bool IsDisableFocusRolloverEvent() const
            {
                return G_Is3WayFlagTrue<Flag_DisableFocusRolloverBit>(Flags);
            }

            unsigned char unknown000[0x21d0];
            MouseState mMouseState[1];
            unsigned char unknown2220[0x2f80 - 0x2220];
            unsigned long Flags;
        };

        // src: PDB 1.10.155 (class, member pMovieImpl)
        class ASMovieRootBase
        {
        public:
            unsigned char unknown000[0x10];
            MovieImpl* pMovieImpl;
        };

        // src: PDB 1.10.155 (struct, members Id, KeyCode, RollOverCnt, MouseIndex)
        struct EventId
        {
            enum IdCode
            {
                Event_MouseDown = 0x000010,
                Event_MouseUp = 0x000020,
                Event_Press = 0x000400,
                Event_Release = 0x000800,
                Event_ReleaseOutside = 0x001000,
                Event_RollOver = 0x002000,
                Event_RollOut = 0x004000,
                Event_DragOver = 0x008000,
                Event_DragOut = 0x010000
            };

            unsigned long Id;
            unsigned char unknown004[4];
            unsigned long KeyCode;
            unsigned char unknown00c[4];
            unsigned char RollOverCnt;
            char MouseIndex;
        };

        // src: PDB 1.10.155 (class, the button's mouse event handler of the script object; earlier slots are the object's own)
        class AvmButtonBase
        {
        public:
            virtual void unknown000();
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
            virtual bool OnMouseEvent(const EventId& evt);
        };

        // src: PDB 1.10.155 (class, the script object interface; ToAvmButttonBase is its third virtual)
        class AvmDisplayObjBase
        {
        public:
            virtual void unknown000();
            virtual void unknown008();
            virtual void unknown010();
            virtual AvmButtonBase* ToAvmButttonBase();
        };

        // src: PDB 1.10.155 (class, base members of the display object)
        class DisplayObjectBase
        {
        public:
            enum
            {
                Mask_Unloaded = 0x10,
                Mask_Unloading = 0x1000
            };

            MovieImpl* GetMovieImpl() const { return pASRoot->pMovieImpl; }
            bool IsUnloaded() const { return (Flags & Mask_Unloaded) != 0; }
            bool IsUnloadQueuedUp() const { return (Depth < -1); }
            bool IsUnloading() const { return (Flags & Mask_Unloading) != 0 || IsUnloadQueuedUp(); }
            bool HasAvmObject() const { return AvmObjOffset != 0; }
            AvmDisplayObjBase* GetAvmObjImpl()
            {
                return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned*>(this) + AvmObjOffset);
            }

            virtual void unknown000();

            unsigned char unknown008[0x18];
            ASMovieRootBase* pASRoot;
            unsigned char unknown028[4];
            int Depth;
            unsigned char unknown030[0x6a - 0x30];
            unsigned short Flags;
            unsigned char BlendMode;
            unsigned char AvmObjOffset;
        };

        // src: PDB 1.10.155 (class, base of the button; the flags member of the interactive object)
        class InteractiveObject : public DisplayObjectBase
        {
        public:
            bool GetTrackAsMenu() const { return (Flags2 & 0x4000) != 0; }

            unsigned char unknown070[0xb8 - 0x70];
            unsigned long Flags2;
            unsigned char unknown0bc[0x168 - 0xbc];
        };

        // src: PDB 1.10.155 (enumeration of the button record)
        struct ButtonRecord
        {
            enum MouseState
            {
                MouseUp,
                MouseDown,
                MouseOver
            };
        };

        // src: PDB 1.10.155 (class, base InteractiveObject, member MouseState, SwitchState, OnMouseEvent)
        class Button : public InteractiveObject
        {
        public:
            virtual bool OnMouseEvent(const EventId& evt);
            void SwitchState();
            AvmButtonBase* GetAvmButton() { return GetAvmObjImpl()->ToAvmButttonBase(); }

            ButtonRecord::MouseState MouseState;
        };

        bool Button::OnMouseEvent(const EventId& evt)
        {
            if (IsUnloading() || IsUnloaded())
                return false;
            bool handlerFound = false;

            if (evt.RollOverCnt == 0)
            {
                const GFx::MouseState& ms = *GetMovieImpl()->GetMouseState(evt.MouseIndex);

                switch (evt.Id)
                {
                case EventId::Event_RollOut:
                case EventId::Event_ReleaseOutside:
                    MouseState = ButtonRecord::MouseUp;
                    break;

                case EventId::Event_MouseUp:
                case EventId::Event_Release:
                    MouseState = ButtonRecord::MouseOver;
                    break;
                case EventId::Event_RollOver:
                    if (GetTrackAsMenu() && (ms.GetPrevButtonsState() & GFx::MouseState::MouseButton_Left))
                        MouseState = ButtonRecord::MouseDown;
                    else if (!(ms.GetButtonsState() & GFx::MouseState::MouseButton_Left))
                        MouseState = ButtonRecord::MouseOver;
                    else
                        return false;
                    break;
                case EventId::Event_DragOut:
                    if (GetTrackAsMenu())
                        MouseState = ButtonRecord::MouseUp;
                    else
                        MouseState = ButtonRecord::MouseOver;
                    break;

                case EventId::Event_MouseDown:
                case EventId::Event_Press:
                case EventId::Event_DragOver:
                    MouseState = ButtonRecord::MouseDown;
                    break;

                default:
                    break;
                }

                SwitchState();
            }

            if (GetMovieImpl()->IsDisableFocusRolloverEvent() &&
                (evt.Id == EventId::Event_RollOver || evt.Id == EventId::Event_RollOut) &&
                evt.KeyCode != 0)
                return handlerFound;

            if (HasAvmObject())
                handlerFound = GetAvmButton()->OnMouseEvent(evt);
            return handlerFound;
        }
    }
}
}   // namespace f4m_1422748c0

// @f4 0x142274c60
namespace f4m_142274c60 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0xd];
    signed char m11; // +0x11
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72(Object*);
};

void FUN_142204300(void*, int);

void FUN_142274c60(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 == 8)
    {
        FUN_142204300(apArg1, apArg2->m11);
    }
    apArg1->vf72(apArg2);
}
}   // namespace f4m_142274c60

// @f4 0x142274ca0
namespace f4m_142274ca0 {
struct MovieImpl
{
    uint8_t pad0[0x10];
    void* m10;
};

struct InteractiveObject
{
    virtual void vf0();
    uint8_t pad8[0x62];
    uint16_t m6a;
    uint8_t pad6c[0x4c];
    uint32_t m_flags;
};

struct CharEntry
{
    InteractiveObject* pChar;
    void* m8;
};

struct StateCharacters
{
    void* m0;
    CharEntry* Data;
    uint64_t Size;
    uint64_t Capacity;
};

struct Button
{
    uint8_t pad0[0x20];
    MovieImpl* m20;
    uint8_t pad28[0x90];
    uint32_t m_flags;
    uint8_t padbc[0x24];
    StateCharacters States[4];
};

void FUN_142203f40(InteractiveObject* pChar);

typedef void (*VoidFn)(InteractiveObject*);
typedef int (*IntBoolFn)(InteractiveObject*, bool);

void FUN_142274ca0(Button* self)
{
    uint8_t bNoAdvance = (uint8_t)((self->m_flags >> 3) & 1);
    if (self->m20->m10 != 0)
    {
        for (int stateIdx = 0; stateIdx < 4; ++stateIdx)
        {
            StateCharacters* state = &self->States[stateIdx];
            for (uint64_t i = 0; i < state->Size; ++i)
            {
                InteractiveObject* ch = state->Data[i].pChar;
                if (ch != 0)
                {
                    InteractiveObject* pchar = ((uint8_t)(ch->m6a >> 7) & 1) ? ch : 0;
                    if (pchar != 0)
                    {
                        if (((uint8_t)(self->m_flags >> 3) & 1) || bNoAdvance)
                        {
                            pchar->m_flags |= 8;
                        }
                        else
                        {
                            pchar->m_flags &= ~8u;
                        }
                        (*(VoidFn*)(*(uintptr_t*)pchar + 0x340))(pchar);
                        int res = (*(IntBoolFn*)(*(uintptr_t*)pchar + 0x338))(
                            pchar,
                            ((uint8_t)(pchar->m_flags >> 0x15) & 1) != 0 && ((uint8_t)(pchar->m_flags >> 0x16) & 1) == 0);
                        switch (res)
                        {
                        case 1:
                            FUN_142203f40(pchar);
                            break;
                        case -1:
                            pchar->m_flags |= 0x400000;
                            break;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142274ca0

// @f4 0x142274de0
namespace f4m_142274de0 {
// src: PC_PDB_2019 0x142274de0 (function name, class names)
// src: PDB 1.10.155 (members, helper names, layouts, base classes, enum values, virtual slots, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, GetSize, operator[])
    template <class T, int Id, class Policy>
    class ArrayLH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        const T& operator[](unsigned __int64 index) const { return Data[index]; }

        T* Data;
        unsigned __int64 Size;
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (member, GetPtr)
    template <class T>
    class Ptr
    {
    public:
        T* GetPtr() const { return pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (class)
    struct ArrayDefaultPolicy
    {
    };

    namespace GFx
    {
        class InteractiveObject;
        class MovieImpl;

        // src: PDB 1.10.155 (members, GetMovieImpl)
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
        };

        // src: PDB 1.10.155 (members, Mask_InteractiveObject, GetMovieImpl, IsInteractiveObject, CharToInteractiveObject)
        class DisplayObjectBase
        {
        public:
            enum FlagMasks
            {
                Mask_InteractiveObject = 0x80
            };

            virtual ~DisplayObjectBase();

            bool IsInteractiveObject() const { return (Flags & Mask_InteractiveObject) != 0; }
            inline InteractiveObject* CharToInteractiveObject();
            MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }

            uint8_t unknown008[0x18];
            ASMovieRootBase* pASRoot;
            uint8_t unknown028[0x42];
            unsigned short Flags;
            uint8_t unknown06c[0x4];
        };

        // src: PDB 1.10.155 (base, layout)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            uint8_t unknown070[0x20];
        };

        // src: PDB 1.10.155 (base, slots, members, flag masks and their helpers, ModifyOptimizedPlayList)
        class InteractiveObject : public DisplayObject
        {
        public:
            enum FlagMasks
            {
                Mask_NoAdvanceLocal = 0x4,
                Mask_OptAdvList = 0x200000,
                Mask_MarkedToRemoveFromOptAdvList = 0x400000
            };

            virtual void unknownVirtual008();
            virtual void unknownVirtual010();
            virtual void unknownVirtual018();
            virtual void unknownVirtual020();
            virtual void unknownVirtual028();
            virtual void unknownVirtual030();
            virtual void unknownVirtual038();
            virtual void unknownVirtual040();
            virtual void unknownVirtual048();
            virtual void unknownVirtual050();
            virtual void unknownVirtual058();
            virtual void unknownVirtual060();
            virtual void unknownVirtual068();
            virtual void unknownVirtual070();
            virtual void unknownVirtual078();
            virtual void unknownVirtual080();
            virtual void unknownVirtual088();
            virtual void unknownVirtual090();
            virtual void unknownVirtual098();
            virtual void unknownVirtual0a0();
            virtual void unknownVirtual0a8();
            virtual void unknownVirtual0b0();
            virtual void unknownVirtual0b8();
            virtual void unknownVirtual0c0();
            virtual void unknownVirtual0c8();
            virtual void unknownVirtual0d0();
            virtual void unknownVirtual0d8();
            virtual void unknownVirtual0e0();
            virtual void unknownVirtual0e8();
            virtual void unknownVirtual0f0();
            virtual void unknownVirtual0f8();
            virtual void unknownVirtual100();
            virtual void unknownVirtual108();
            virtual void unknownVirtual110();
            virtual void unknownVirtual118();
            virtual void unknownVirtual120();
            virtual void unknownVirtual128();
            virtual void unknownVirtual130();
            virtual void unknownVirtual138();
            virtual void unknownVirtual140();
            virtual void unknownVirtual148();
            virtual void unknownVirtual150();
            virtual void unknownVirtual158();
            virtual void unknownVirtual160();
            virtual void unknownVirtual168();
            virtual void unknownVirtual170();
            virtual void unknownVirtual178();
            virtual void unknownVirtual180();
            virtual void unknownVirtual188();
            virtual void unknownVirtual190();
            virtual void unknownVirtual198();
            virtual void unknownVirtual1a0();
            virtual void unknownVirtual1a8();
            virtual void unknownVirtual1b0();
            virtual void unknownVirtual1b8();
            virtual void unknownVirtual1c0();
            virtual void unknownVirtual1c8();
            virtual void unknownVirtual1d0();
            virtual void unknownVirtual1d8();
            virtual void unknownVirtual1e0();
            virtual void unknownVirtual1e8();
            virtual void unknownVirtual1f0();
            virtual void unknownVirtual1f8();
            virtual void unknownVirtual200();
            virtual void unknownVirtual208();
            virtual void unknownVirtual210();
            virtual void unknownVirtual218();
            virtual void unknownVirtual220();
            virtual void unknownVirtual228();
            virtual void unknownVirtual230();
            virtual void unknownVirtual238();
            virtual void unknownVirtual240();
            virtual void unknownVirtual248();
            virtual void unknownVirtual250();
            virtual void unknownVirtual258();
            virtual void unknownVirtual260();
            virtual void unknownVirtual268();
            virtual void unknownVirtual270();
            virtual void unknownVirtual278();
            virtual void unknownVirtual280();
            virtual void unknownVirtual288();
            virtual void unknownVirtual290();
            virtual void unknownVirtual298();
            virtual void unknownVirtual2a0();
            virtual void unknownVirtual2a8();
            virtual void unknownVirtual2b0();
            virtual void unknownVirtual2b8();
            virtual void unknownVirtual2c0();
            virtual void unknownVirtual2c8();
            virtual void unknownVirtual2d0();
            virtual void unknownVirtual2d8();
            virtual void unknownVirtual2e0();
            virtual void unknownVirtual2e8();
            virtual void unknownVirtual2f0();
            virtual void unknownVirtual2f8();
            virtual void unknownVirtual300();
            virtual void unknownVirtual308();
            virtual void unknownVirtual310();
            virtual void unknownVirtual318();
            virtual void unknownVirtual320();
            virtual void unknownVirtual328();
            virtual void unknownVirtual330();
            virtual int CheckAdvanceStatus(bool);
            virtual void PropagateNoAdvanceGlobalFlag();
            virtual void PropagateNoAdvanceLocalFlag();

            void SetNoAdvanceLocalFlag(bool value)
            {
                if (value)
                {
                    Flags |= Mask_NoAdvanceLocal;
                }
                else
                {
                    Flags &= ~Mask_NoAdvanceLocal;
                }
            }
            bool IsNoAdvanceLocalFlagSet() const { return (Flags & Mask_NoAdvanceLocal) != 0; }
            bool IsOptAdvListFlagSet() const { return (Flags & Mask_OptAdvList) != 0; }
            void MarkToRemoveFromOptimizedPlayList() { Flags |= Mask_MarkedToRemoveFromOptAdvList; }
            bool IsMarkedToRemoveFromOptimizedPlayList() const { return (Flags & Mask_MarkedToRemoveFromOptAdvList) != 0; }

            void AddToOptimizedPlayList();

            // the node joins the optimized list (1) or is marked to leave it (-1)
            void ModifyOptimizedPlayList()
            {
                switch (CheckAdvanceStatus(IsOptAdvListFlagSet() && !IsMarkedToRemoveFromOptimizedPlayList()))
                {
                case 1:
                    AddToOptimizedPlayList();
                    break;
                case -1:
                    MarkToRemoveFromOptimizedPlayList();
                    break;
                }
            }

            uint8_t unknown090[0x28];
            unsigned long Flags;
            uint8_t unknown0bc[0x1c];
        };

        InteractiveObject* DisplayObjectBase::CharToInteractiveObject()
        {
            return IsInteractiveObject() ? static_cast<InteractiveObject*>(this) : 0;
        }

        // src: PDB 1.10.155 (StateCharacters, CharToRec, members, layout)
        class Button : public InteractiveObject
        {
        public:
            struct CharToRec
            {
                Ptr<DisplayObjectBase> Char;
                const void* Record;
            };

            struct StateCharacters
            {
                void* pRenNode;
                ArrayLH<CharToRec, 2, ArrayDefaultPolicy> Characters;
            };

            virtual void PropagateNoAdvanceLocalFlag();

            void* pDef;
            StateCharacters States[4];
            uint8_t unknown160[0x10];
        };

        void Button::PropagateNoAdvanceLocalFlag()
        {
            // every state's characters inherit this button's local no-advance state
            bool localValue = IsNoAdvanceLocalFlagSet();
            if (!GetMovieImpl())
            {
                return;
            }

            for (unsigned __int64 state = 0; state < sizeof(States) / sizeof(States[0]); ++state)
            {
                const ArrayLH<CharToRec, 2, ArrayDefaultPolicy>& characters = States[state].Characters;
                for (unsigned __int64 i = 0; i < characters.GetSize(); ++i)
                {
                    DisplayObjectBase* object = characters[i].Char.GetPtr();
                    if (!object)
                    {
                        continue;
                    }
                    InteractiveObject* child = object->CharToInteractiveObject();
                    if (child)
                    {
                        child->SetNoAdvanceLocalFlag(IsNoAdvanceLocalFlagSet() || localValue);
                        child->PropagateNoAdvanceLocalFlag();
                        child->ModifyOptimizedPlayList();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142274de0
