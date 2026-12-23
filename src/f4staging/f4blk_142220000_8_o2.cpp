// src/f4staging/f4blk_142220000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x142228000
namespace f4m_142228000 {
namespace Scaleform { namespace GFx
{
    class ASStringManager;

    class ASStringNode
    {
    public:
        void AddRef() { RefCount++; }
        void Release()
        {
            if (--RefCount == 0)
                ReleaseNode();
        }

        void ReleaseNode();

        const char*      pData;
        ASStringManager* pManager;
        ASStringNode*    pNextAlloc;
        uint32_t         RefCount;
        uint32_t         HashFlags;
        uint32_t         Size;
    };

    class ASConstString
    {
    protected:
        void AssignNode(ASStringNode* pnode) const
        {
            pnode->AddRef();
            pNode->Release();
            pNode = pnode;
        }

        mutable ASStringNode* pNode;
    };

    class ASString : public ASConstString
    {
    public:
        void operator=(const ASString& src) { AssignNode(src.pNode); }
    };
} }

namespace Scaleform { namespace GFx { namespace AS3
{
    class Value;
} } }

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {
    using namespace Scaleform::GFx;
    using namespace Scaleform::GFx::AS3;

    class Event
    {
    public:
        virtual ~Event();

        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        uint64_t unk58;
    };

    class StatusEvent : public Event
    {
    public:
        void levelSet(Value const& result, ASString const& value);

        ASString Code;
        ASString Level;
    };

    // src: PC_PDB_2019 0x142228000
    void StatusEvent::levelSet(Value const& result, ASString const& value)
    {
        Level = value;
    }
} } } } }
}   // namespace f4m_142228000

// @f4 0x142228030
namespace f4m_142228030 {
namespace Scaleform {
template <class T> inline T TwipsToPixels(T x) { return T(x * 0.05); }
namespace GFx { namespace AS3 {
namespace Instances { namespace fl_events {
class GestureEvent {
public:
    char pad[0x68];
    double LocalX;
    void localXGet(double& result);
    void InitLocalCoords();
};
// src: PC_PDB_2019 0x142228030
void GestureEvent::localXGet(double& result)
{
    InitLocalCoords();
    result = TwipsToPixels(LocalX);
}
}}}}}
}   // namespace f4m_142228030

// @f4 0x142228070
namespace f4m_142228070 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_events {

class MouseEvent
{
public:
    void localXGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    double localX;
};

// src: STRING "localX" (property getter of the ActionScript class flash.events.MouseEvent)
void MouseEvent::localXGet(double& result)
{
    result = localX * 0.05;   // twips to pixels
}

}
}
}
}
}
}   // namespace f4m_142228070

// @f4 0x142228090
namespace f4m_142228090 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			namespace Instances
			{
				namespace fl_events
				{
					class TouchEvent
					{
					public:
						void localXGet(double& result);

					protected:
						void InitLocalCoords();

					public:
						uint8_t unk00[0x70];
						double LocalX;  // 70
					};

					// src: PC_PDB_2019 0x142228090
					void TouchEvent::localXGet(double& result)
					{
						InitLocalCoords();
						result = LocalX * 0.05;
					}
				}
			}
		}
	}
}
}   // namespace f4m_142228090

// @f4 0x1422280d0
namespace f4m_1422280d0 {
// src: PC_PDB_2019 0x1422280d0
// GFx AS3 GestureEvent: setter for the local X coordinate, which the event stores in twips.
// The 2019 PDB names the twin TouchEvent::localXSet; this build's function is GestureEvent's
// (it calls GestureEvent::InitLocalCoords and writes LocalX at +0x68).

namespace Scaleform { namespace GFx { namespace AS3 {

// AS3 value; only passed by reference here.
class Value
{
public:
    unsigned long Flags;        // +0x00
    unsigned long long Bonus;   // +0x08
    void* Data;                 // +0x10
};

namespace Instances { namespace fl_events {

// Event state shared by the AS3 event classes.
class Event
{
public:
    unsigned char State[0x60];
};

class GestureEvent : public Event
{
public:
    void InitLocalCoords();
    void localXSet(Value const& result, double value);

    bool AltKey;        // +0x60
    bool CtrlKey;       // +0x61
    bool ShiftKey;      // +0x62
    bool CommandKey;    // +0x63
    bool ControlKey;    // +0x64
    double LocalX;      // +0x68
};

void GestureEvent::localXSet(Value const& result, double value)
{
    InitLocalCoords();
    LocalX = value * 20.0;
}

}}}}}
}   // namespace f4m_1422280d0

// @f4 0x142228100
namespace f4m_142228100 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class MouseEvent
{
public:
    void localXSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    double localX;
};

// src: STRING "localX" (property setter of the ActionScript class flash.events.MouseEvent)
void MouseEvent::localXSet(const Value&, double value)
{
    localX = value * 20.0;   // pixels to twips
}

}
}
}
}
}
}   // namespace f4m_142228100

// @f4 0x142228110
namespace f4m_142228110 {
// src: PC_PDB_2019 0x142228110
// TouchEvent::localXSet: refresh the local coordinates, then store the value scaled to twips.
void FUN_142222850(void *self);

void FUN_142228110(char *self, const void *result, double value)
{
	FUN_142222850(self);
	*reinterpret_cast<double *>(self + 0x70) = value * 20.0;
}
}   // namespace f4m_142228110

// @f4 0x142228140
namespace f4m_142228140 {
// src: PC_PDB_2019 0x142228140 (function name, class names)
// src: PDB 1.10.155 (member names, parameter names, layouts)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            namespace Instances
            {
                namespace fl_events
                {
                    class GestureEvent
                    {
                    public:
                        void localYGet(double& result);
                        // src: PC_PDB_2019 0x142222370
                        void InitLocalCoords();

                        uint8_t unknown000[0x70];
                        double LocalY;
                    };

                    void GestureEvent::localYGet(double& result)
                    {
                        InitLocalCoords();
                        result = LocalY * 0.05;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142228140

// @f4 0x142228180
namespace f4m_142228180 {
struct Record_142228180 { unsigned char unknown[0x78]; double value; };

void FUN_142228180(const Record_142228180* self, double* result)
{
    *result = self->value * 0.05;
}
}   // namespace f4m_142228180

// @f4 0x1422281a0
namespace f4m_1422281a0 {
// src: PC_PDB_2019 0x1422281a0 (function name, class names)
// src: PDB 1.10.155 (member names, parameter names, layouts)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            namespace Instances
            {
                namespace fl_events
                {
                    class TouchEvent
                    {
                    public:
                        void localYGet(double& result);

                    protected:
                        // src: PC_PDB_2019 0x142222850
                        void InitLocalCoords();

                        uint8_t unknown000[0x78];
                        double LocalY;
                    };

                    void TouchEvent::localYGet(double& result)
                    {
                        InitLocalCoords();
                        result = LocalY * 0.05;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1422281a0

// @f4 0x1422281e0
namespace f4m_1422281e0 {
// Scaleform AS3 event objects live in the player's action-script object heap.
namespace Scaleform {
namespace GFx {
namespace AS3 {

// An action-script value: a flag word, an 8-byte bonus slot and an 8-byte payload.
class Value
{
public:
    unsigned Flags;             // 0x00
    unsigned unk04;             // 0x04
    unsigned long long Bonus;   // 0x08
    unsigned long long v;       // 0x10
};

namespace Instances {
namespace fl_events {

// Gesture events own the helper that fills in the local coordinates from the
// stage coordinates; touch events call it instead of duplicating the maths.
class GestureEvent
{
public:
    void InitLocalCoords();
};

// src: PC_PDB_2019 0x1422281e0
class TouchEvent
{
public:
    unsigned long long unk00;   // 0x00
    unsigned long long unk08;   // 0x08
    unsigned long long unk10;   // 0x10
    unsigned long long unk18;   // 0x18
    unsigned long long unk20;   // 0x20
    unsigned long long unk28;   // 0x28
    unsigned long long unk30;   // 0x30
    unsigned long long unk38;   // 0x38
    unsigned long long unk40;   // 0x40
    unsigned long long unk48;   // 0x48
    unsigned long long unk50;   // 0x50
    unsigned long long unk58;   // 0x58
    unsigned long long unk60;   // 0x60
    unsigned long long unk68;   // 0x68
    double LocalY;              // 0x70
    double unk78;               // 0x78
    double unk80;               // 0x80
    double unk88;               // 0x88
    double unk90;               // 0x90
    double unk98;               // 0x98
    unsigned long long unkA0;   // 0xA0
    long TouchPointID;          // 0xA8
    bool PrimaryPoint;          // 0xAC
    bool LocalInitialized;      // 0xAD

    void localYSet(Value const& result, double value);
};

void TouchEvent::localYSet(Value const& result, double value)
{
    // Both classes derive from Event, so the shared helper operates on this object.
    reinterpret_cast<GestureEvent*>(this)->InitLocalCoords();

    // Action script works in pixels, the event records twips.
    LocalY = value * 20.0;
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422281e0

// @f4 0x142228210
namespace f4m_142228210 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class MouseEvent
{
public:
    void localYSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70;
    double localY;
};

// src: STRING "localY" (property setter of the ActionScript class flash.events.MouseEvent)
void MouseEvent::localYSet(const Value&, double value)
{
    localY = value * 20.0;   // pixels to twips
}

}
}
}
}
}
}   // namespace f4m_142228210

// @f4 0x142228220
namespace f4m_142228220 {
// src: PC_PDB_2019 0x142228220
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::FUN_142228220
// The setter refreshes the cached local coordinates, then stores the Y value
// converted to twips (20 twips per pixel).

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value
{
public:
    uint8_t pad[32];
};

namespace Instances {
namespace fl_events {

class TouchEvent
{
public:
    void FUN_142228220(Value const& result, double value);

protected:
    void InitLocalCoords();

private:
    uint8_t pad[0x78];
    double LocalY;
};

void TouchEvent::FUN_142228220(Value const& result, double value)
{
    InitLocalCoords();
    LocalY = value * 20.0;
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142228220

// @f4 0x142228250
namespace f4m_142228250 {
struct Record_142228250
{
    unsigned char unknown[0x68];
    unsigned __int64 value;
};

void FUN_142228250(const Record_142228250* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_142228250

// @f4 0x142228260
namespace f4m_142228260 {
struct Source_142228260 { unsigned char unknown[0x10]; uint64_t value; };
struct Target_142228260 { unsigned char unknown[0x68]; uint64_t value; };

void FUN_142228260(Target_142228260* target, const Source_142228260* source)
{
    target->value = source->value;
}
}   // namespace f4m_142228260

// @f4 0x142228270
namespace f4m_142228270 {
// src: PC_PDB_2019 0x142228270 (function name, class names)
// src: PDB 1.10.155 (member names, parameter names, layouts)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            namespace Instances
            {
                namespace fl_events
                {
                    class TransformGestureEvent
                    {
                    public:
                        void offsetXGet(double& result);

                    protected:
                        // src: PC_PDB_2019 0x142222c50
                        void InitLocalCoords();

                        uint8_t unknown000[0xa0];
                        double LocalOffsetX;
                    };

                    void TransformGestureEvent::offsetXGet(double& result)
                    {
                        InitLocalCoords();
                        result = LocalOffsetX * 0.05;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142228270

// @f4 0x1422282b0
namespace f4m_1422282b0 {
struct Object_1422282b0
{
    uint8_t unk00[0xa0];             
    double unkA0;                    
};

void FUN_142222c50(Object_1422282b0* object, double x, double y);

void FUN_1422282b0(Object_1422282b0* object, double x, double y)
{
    FUN_142222c50(object, x, y);
    object->unkA0 = y * 20.0;
}
}   // namespace f4m_1422282b0

// @f4 0x1422282f0
namespace f4m_1422282f0 {
struct AnimationState_1422282f0
{
    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
    uint64_t unk18;  
    uint64_t unk20;  
    uint64_t unk28;  
    uint64_t unk30;  
    uint64_t unk38;  
    uint64_t unk40;  
    uint64_t unk48;  
    uint64_t unk50;  
    uint64_t unk58;  
    uint64_t unk60;  
    uint64_t unk68;  
    uint64_t unk70;  
    uint64_t unk78;  
    uint64_t unk80;  
    uint64_t unk88;  
    uint64_t unk90;  
    uint64_t unk98;  
    uint64_t unka0;  
    double value;    
};

void FUN_142222c50(AnimationState_1422282f0* state, double* out);

void FUN_1422282f0(AnimationState_1422282f0* state, double* out)
{
    FUN_142222c50(state, out);
    *out = state->value * 0.05;
}
}   // namespace f4m_1422282f0

// @f4 0x142228330
namespace f4m_142228330 {
struct State_142228330
{
    uint8_t unk00[0xa8];         
    double unkA8;                
};

void FUN_142222c50(State_142228330* state, float weight, double seconds);

void FUN_142228330(State_142228330* state, float weight, double seconds)
{
    FUN_142222c50(state, weight, seconds);
    state->unkA8 = seconds * 20.0;
}
}   // namespace f4m_142228330

// @f4 0x142228370
namespace f4m_142228370 {
extern "C" {
extern const char* DAT_14386dd50[];
void* FUN_1421abe60(void* creator, const char* name, size_t length, uint32_t flags);
void FUN_1421aca00(void* node);
}

namespace Scaleform { namespace GFx {

struct ASStringNode
{
    uint64_t unk00;
    void* manager;
    uint64_t unk10;
    int32_t refCount;
};

struct ASStringManager
{
    uint64_t unk00[13];
    ASStringNode emptyNode;
    uint64_t unk88[48];
    void* creator;
};

struct ASStringManagerHolder
{
    uint64_t unk00;
    uint64_t unk08;
    ASStringManager* manager;
};

struct ASStringData
{
    uint64_t unk00[16];
    ASStringManagerHolder* holder;
};

class ASString
{
public:
    ASStringNode* node;
};

namespace AS3 { namespace Instances { namespace fl_events {

class GestureEvent
{
    uint64_t unk00[5];
    ASStringData* data;
    uint64_t unk30[11];
    int32_t phase;

public:
    void phaseGet(ASString& result);
};

// src: PC_PDB_2019 0x142228370
void GestureEvent::phaseGet(ASString& result)
{
    const char* name = DAT_14386dd50[static_cast<int64_t>(phase)];
    if (name != 0)
    {
        void* creator = data->holder->manager->creator;
        size_t length = strlen(name);
        ASStringNode* node = static_cast<ASStringNode*>(FUN_1421abe60(creator, name, length, 0));
        node->refCount += 2;
        ASStringNode* oldNode = result.node;
        if (--oldNode->refCount == 0)
        {
            FUN_1421aca00(oldNode);
        }
        result.node = node;
        if (--node->refCount == 0)
        {
            FUN_1421aca00(node);
        }
    }
    else
    {
        ASStringNode* oldNode = result.node;
        ASStringManager* mgr = static_cast<ASStringManager*>(oldNode->manager);
        ASStringNode* node = &mgr->emptyNode;
        ++node->refCount;
        oldNode = result.node;
        if (--oldNode->refCount == 0)
        {
            FUN_1421aca00(oldNode);
        }
        result.node = node;
    }
}

}}} }}
}   // namespace f4m_142228370

// @f4 0x142228420
namespace f4m_142228420 {
struct ASStringManager { char unk00[0x68]; char emptyNode[1]; };
struct ASStringNode { const char* pData; ASStringManager* pManager; };
struct ASString { ASStringNode* pNode; };
class GestureEvent
{
public:
    char unk00[0x88];
    int Phase;
    void FUN_142228420(const void* result, const ASString& value);
};
// src: PC_PDB_2019 0x142228420
void GestureEvent::FUN_142228420(const void* result, const ASString& value)
{
    ASStringNode* n = value.pNode;
    if ((char*)n == (char*)n->pManager + 0x68) { Phase = 0; return; }
    const char* s = n->pData;
    if (!strcmp(s, "all")) Phase = 1;
    else if (!strcmp(s, "begin")) Phase = 2;
    else if (!strcmp(s, "end")) Phase = 3;
    else if (!strcmp(s, "update")) Phase = 4;
    else Phase = 0;
}
}   // namespace f4m_142228420

// @f4 0x142228510
namespace f4m_142228510 {
// src: PC_PDB_2019 0x142228510
//
// TouchEvent::pressureGet: hands the event's pressure value to the caller's
// out parameter. The event's base classes are not modelled here, so the value is
// reached by the offset it sits at.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_events
{
class TouchEvent
{
public:
	void pressureGet(double& result);
};

void TouchEvent::pressureGet(double& result)
{
	double* pPressure = (double*)((char*)this + 0xa0);
	result = *pPressure;
}
}
}
}
}
}
}   // namespace f4m_142228510

// @f4 0x142228520
namespace f4m_142228520 {
struct Transform_142228520
{
    uint8_t unk00[0xa0];   
    double value;          
};

void FUN_142228520(Transform_142228520* self, double unused, double value)
{
    self->value = value;
}
}   // namespace f4m_142228520

// @f4 0x142228530
namespace f4m_142228530 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace GFx { namespace AS3 {

struct Value;

namespace Instances { namespace fl_events {

struct Event
{
    uint8_t unknown000[0x5c];
    uint8_t flags;
};

}}}}}

void FUN_142228530(Scaleform::GFx::AS3::Instances::fl_events::Event* object, const Scaleform::GFx::AS3::Value& result)
{
    if ((object->flags & 2) != 0)
        object->flags |= 4;
}
}   // namespace f4m_142228530

// @f4 0x142228540
namespace f4m_142228540 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_142228560(void*, Object*);

void* FUN_142228540(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_142228560(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142228540

// @f4 0x142228560
namespace f4m_142228560 {
struct InteractiveObject
{
    uint64_t field0;
    uint64_t field8;
    uint64_t field10;
    uint64_t field18;
    uint32_t RefCount;
};

struct SPtr
{
    InteractiveObject* pObject;
};

struct Event
{
    uint64_t field0;
    uint8_t pad8[0x50];
    uint64_t field58;
};

struct FocusEvent
{
    Event base;
    bool ShiftKey;
    uint32_t KeyCode;
    SPtr RelatedObj;

    void FUN_142228560(SPtr& result);
};

extern "C" void FUN_1420c6790(InteractiveObject*);

void FocusEvent::FUN_142228560(SPtr& result)
{
    if (&RelatedObj != &result)
    {
        if (RelatedObj.pObject != 0)
        {
            RelatedObj.pObject->RefCount = (RelatedObj.pObject->RefCount + 1U) & 0x8fbfffffU;
        }
        if (result.pObject != 0)
        {
            if (((uintptr_t)result.pObject & 1U) != 0)
            {
                result.pObject = (InteractiveObject*)((uint8_t*)result.pObject - 1);
            }
            else if ((result.pObject->RefCount & 0x3fffffU) != 0)
            {
                InteractiveObject* oldObject = result.pObject;
                result.pObject->RefCount = result.pObject->RefCount - 1U;
                FUN_1420c6790(oldObject);
            }
        }
        result.pObject = RelatedObj.pObject;
    }
}
}   // namespace f4m_142228560

// @f4 0x1422285e0
namespace f4m_1422285e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_142228600(void*, Object*);

void* FUN_1422285e0(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_142228600(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1422285e0

// @f4 0x142228600
namespace f4m_142228600 {
struct InteractiveObject
{
    uint64_t field0;
    uint64_t field8;
    uint64_t field10;
    uint64_t field18;
    uint32_t RefCount;
};

struct SPtr
{
    InteractiveObject* pObject;
};

struct Event
{
    uint64_t field0;
    uint8_t pad8[0x50];
    uint64_t field58;
};

struct FocusEvent
{
    Event base;
    bool ShiftKey;
    uint32_t KeyCode;
    SPtr RelatedObj;

    void FUN_142228560(SPtr& result);
};

extern "C" void FUN_1420c6790(InteractiveObject*);

void FocusEvent::FUN_142228560(SPtr& result)
{
    if (&RelatedObj != &result)
    {
        if (RelatedObj.pObject != 0)
        {
            RelatedObj.pObject->RefCount = (RelatedObj.pObject->RefCount + 1U) & 0x8fbfffffU;
        }
        if (result.pObject != 0)
        {
            if (((uintptr_t)result.pObject & 1U) != 0)
            {
                result.pObject = (InteractiveObject*)((uint8_t*)result.pObject - 1);
            }
            else if ((result.pObject->RefCount & 0x3fffffU) != 0)
            {
                InteractiveObject* oldObject = result.pObject;
                result.pObject->RefCount = result.pObject->RefCount - 1U;
                FUN_1420c6790(oldObject);
            }
        }
        result.pObject = RelatedObj.pObject;
    }
}
}   // namespace f4m_142228600

// @f4 0x142228680
namespace f4m_142228680 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_1422286a0(void*, Object*);

void* FUN_142228680(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_1422286a0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142228680

// @f4 0x1422286a0
namespace f4m_1422286a0 {
struct RefCounted_1422286a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;  
};

struct Holder_1422286a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    RefCounted_1422286a0* ptr;  
};

void FUN_1420c6790(RefCounted_1422286a0* object);

void FUN_1422286a0(Holder_1422286a0* holder, RefCounted_1422286a0** target)
{
    RefCounted_1422286a0* const* slot = &holder->ptr;
    if (slot == target)
        return;

    RefCounted_1422286a0* old = holder->ptr;
    if (old != 0)
        old->flags = (old->flags + 1) & 0x8fbfffff;

    RefCounted_1422286a0* incoming = *target;
    if (incoming != 0)
    {
        if ((uintptr_t)incoming & 1)
        {
            *target = (RefCounted_1422286a0*)((uintptr_t)incoming - 1);
        }
        else if ((incoming->flags & 0x3fffff) != 0)
        {
            incoming->flags = incoming->flags - 1;
            FUN_1420c6790(incoming);
        }
    }

    *target = holder->ptr;
}
}   // namespace f4m_1422286a0

// @f4 0x142228720
#pragma push_macro("F4_GFX_SPTR_DECL")
namespace f4m_142228720 {
#ifndef F4_GFX_SPTR_DECL
#define F4_GFX_SPTR_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
template<class T> class SPtr { public: SPtr& SetPtr(T*); };
}}}
#endif
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class InteractiveObject; } } } } }
struct Binding_142228720 { unsigned char unknown[0x68]; Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject> value; };

void FUN_142228720(Binding_142228720* self, void*, Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject* value)
{
    self->value.SetPtr(value);
}
}   // namespace f4m_142228720
#pragma pop_macro("F4_GFX_SPTR_DECL")

// @f4 0x142228730
#pragma push_macro("F4_GFX_SPTR_DECL")
namespace f4m_142228730 {
#ifndef F4_GFX_SPTR_DECL
#define F4_GFX_SPTR_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
template<class T> class SPtr { public: SPtr& SetPtr(T*); };
}}}
#endif
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class InteractiveObject; } } } } }
struct Binding_142228730 { unsigned char unknown[0x68]; Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject> value; };

void FUN_142228730(Binding_142228730* self, void*, Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject* value)
{
    self->value.SetPtr(value);
}
}   // namespace f4m_142228730
#pragma pop_macro("F4_GFX_SPTR_DECL")

// @f4 0x142228740
#pragma push_macro("F4_GFX_SPTR_DECL")
namespace f4m_142228740 {
#ifndef F4_GFX_SPTR_DECL
#define F4_GFX_SPTR_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
template<class T> class SPtr { public: SPtr& SetPtr(T*); };
}}}
#endif
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class InteractiveObject; } } } } }
struct Binding_142228740 { unsigned char unknown[0x68]; Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject> value; };

void FUN_142228740(Binding_142228740* self, void*, Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject* value)
{
    self->value.SetPtr(value);
}
}   // namespace f4m_142228740
#pragma pop_macro("F4_GFX_SPTR_DECL")

// @f4 0x142228750
namespace f4m_142228750 {
struct Container_142224b70;

struct Context_142228750;
struct Element_142228750;
struct Object2_142228750;
struct Region_142228750;
struct State_142228750;

int64_t FUN_142215a90(Region_142228750** slots, Context_142228750* context, uint64_t mask);
bool FUN_1420b5ec0(uint64_t* value);
bool FUN_1420d6340(uint64_t* value, void* arg);
void FUN_142224b70(Container_142224b70*,uint64_t);
void FUN_142224680(State_142228750* state, Context_142228750* context, bool flag, uint64_t count);

struct Filter_142228750 {
    uint64_t unk00;    
    uint64_t unk08;    
    uint64_t unk10;    
    uint32_t unk18;    
    uint32_t flags;    
};

struct Context_142228750 {
    Filter_142228750* filter;    
};

struct Element_142228750 {
    uint64_t unk00;    
    uint64_t field08;  
    uint64_t unk10;    
    uint64_t unk18;    
    uint64_t unk20;    
};

struct Object2_142228750 {
    Element_142228750* elements;    
    uint64_t count;                 
};

struct Object_142228750 {
    uint64_t unk00;                   
    Object2_142228750* collection; 
    uint64_t unk10;                   
};

struct Region_142228750 {
    uint64_t unk00;               
    uint64_t mask;                
    uint64_t unk10;               
    Object_142228750 entries[1];   
};

struct State_142228750 {
    uint64_t unk00;    
    uint64_t unk08;    
    uint64_t unk10;    
    uint64_t unk18;    
    uint64_t unk20;    
    uint64_t unk28;    
    uint64_t unk30;    
    uint64_t unk38;    
    uint64_t unk40;    
    Region_142228750** slots;    
};

void FUN_142228750(State_142228750* state, void* unused, Context_142228750* context, void* arg4, bool flag)
{
    Region_142228750** slot = state->slots;
    if (!slot)
        return;
    if (!flag)
        ++slot;
    Region_142228750* region = *slot;
    if (!region)
        return;

    uint64_t mask = context->filter->flags & region->mask;
    int64_t index = FUN_142215a90(slot, context, mask);
    if (index < 0)
        return;

    Object_142228750* entry = &region->entries[index];
    if (!entry)
        return;
    Object2_142228750** slot2 = &entry->collection;
    if (!slot2)
        return;
    Object2_142228750* collection = *slot2;

    uint64_t count = collection->count;
    for (uint64_t i = 0; i < count; ++i)
    {
        Element_142228750* element = &collection->elements[i];
        if (FUN_1420b5ec0(&element->field08) && FUN_1420d6340(&element->field08, arg4))
        {
            FUN_142224b70((Container_142224b70*)collection, i);
            FUN_142224680(state, context, flag, collection->count);
            break;
        }
    }
}
}   // namespace f4m_142228750

// @f4 0x142228870
namespace f4m_142228870 {
struct Record_142228870
{
    unsigned char unknown[0xc0];
    unsigned __int64 value;
};

void FUN_142228870(const Record_142228870* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_142228870

// @f4 0x142228880
namespace f4m_142228880 {
struct Record_142228880
{
    unsigned char unknown[0xc0];
    double value;
};

void FUN_142228880(Record_142228880* self, void*, double value)
{
    self->value = value;
}
}   // namespace f4m_142228880

// @f4 0x142228890
namespace f4m_142228890 {
struct Record_142228890
{
    unsigned char unknown[0xb0];
    unsigned __int64 value;
};

void FUN_142228890(const Record_142228890* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_142228890

// @f4 0x1422288a0
namespace f4m_1422288a0 {
struct Record_1422288a0
{
    unsigned char unknown[0xb0];
    double value;
};

void FUN_1422288a0(Record_1422288a0* self, void*, double value)
{
    self->value = value;
}
}   // namespace f4m_1422288a0

// @f4 0x1422288b0
namespace f4m_1422288b0 {
struct Record_1422288b0
{
    unsigned char unknown[0xb8];
    unsigned __int64 value;
};

void FUN_1422288b0(const Record_1422288b0* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_1422288b0

// @f4 0x1422288c0
namespace f4m_1422288c0 {
struct Record_1422288c0
{
    unsigned char unknown[0xb8];
    double value;
};

void FUN_1422288c0(Record_1422288c0* self, void*, double value)
{
    self->value = value;
}
}   // namespace f4m_1422288c0

// @f4 0x1422288d0
namespace f4m_1422288d0 {
struct AllocInfo_1422288d0 {
    uint32_t StatId;
};

struct MemoryHeap_1422288d0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void* Alloc(uintptr_t size, const AllocInfo_1422288d0* info);
    virtual void v11();
    virtual void Free(void* ptr);
    virtual void v13();
    virtual void* AllocAutoHeap(const void* thisPtr, uintptr_t size, const AllocInfo_1422288d0* info);
};

extern MemoryHeap_1422288d0* DAT_146577eb0;
extern uint8_t FUN_142040390(uintptr_t v);
struct ASStringNode_1422288d0; extern void FUN_1421aca00(ASStringNode_1422288d0* node);
struct ASStringNode_1422288d0 { uint8_t unk00[0x18]; uint32_t refCount; uint32_t hashFlags; };
struct Val_1422288d0 { ASStringNode_1422288d0* First; void* Second; };

struct Entry_1422288d0 {
    intptr_t NextInChain;
    Val_1422288d0 Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Clear() {
        ASStringNode_1422288d0* n = Value.First; if (--n->refCount == 0) { FUN_1421aca00(n); }
        NextInChain = -2;
    }
};

struct TableType_1422288d0 {
    uintptr_t EntryCount;
    uintptr_t SizeMask;
};

struct HashSetBase_1422288d0 {
    TableType_1422288d0* pTable;

    __forceinline Entry_1422288d0& E(uintptr_t index) {
        return *(((Entry_1422288d0*)(pTable + 1)) + index);
    }
    void setRawCapacity(void* pmemAddr, uintptr_t newSize);
};

extern void FUN_14221ddb0(HashSetBase_1422288d0* self);
extern void FUN_142215740(HashSetBase_1422288d0* self, void* pmemAddr, const Val_1422288d0& key, uintptr_t hashValue);

// src: PC_PDB_2019 0x1422288d0
void HashSetBase_1422288d0::setRawCapacity(void* pmemAddr, uintptr_t newSize) {
    if (newSize == 0) {
        FUN_14221ddb0(this);
        return;
    }
    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = ((uintptr_t)1) << (FUN_142040390(newSize - 1) + 1);
    }

    HashSetBase_1422288d0 newHash;
    newHash.pTable = 0;
    AllocInfo_1422288d0 info;
    info.StatId = 0x144u;
    newHash.pTable = (TableType_1422288d0*)DAT_146577eb0->AllocAutoHeap(pmemAddr, sizeof(TableType_1422288d0) + sizeof(Entry_1422288d0) * newSize, &info);
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    for (uintptr_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uintptr_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            Entry_1422288d0* e = &E(i);
            if (!e->IsEmpty()) {
                uintptr_t hashValue = (uintptr_t)e->Value.First->hashFlags;
                FUN_142215740(&newHash, pmemAddr, e->Value, hashValue);
                e->Clear();
            }
        }
        DAT_146577eb0->Free(pTable);
    }
    pTable = newHash.pTable;
}
}   // namespace f4m_1422288d0

// @f4 0x142228a20
namespace f4m_142228a20 {
struct Record_142228a20
{
    unsigned char unknown[0x60];
    unsigned char value;
};

void FUN_142228a20(const Record_142228a20* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142228a20

// @f4 0x142228a30
namespace f4m_142228a30 {
struct Record_142228a30
{
    unsigned char unknown[0x62];
    unsigned char value;
};

void FUN_142228a30(const Record_142228a30* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142228a30

// @f4 0x142228a40
namespace f4m_142228a40 {
struct Record_142228a40
{
    unsigned char unknown[0x72];
    unsigned char value;
};

void FUN_142228a40(const Record_142228a40* self, unsigned char* result)
{
    *result = self->value & 1;
}
}   // namespace f4m_142228a40

// @f4 0x142228a50
namespace f4m_142228a50 {
struct Record_142228a50
{
    unsigned char unknown[0x86];
    unsigned char value;
};

void FUN_142228a50(const Record_142228a50* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142228a50

// @f4 0x142228a60
namespace f4m_142228a60 {
struct Record_142228a60
{
    unsigned char unknown[0x62];
    unsigned char value;
};

void FUN_142228a60(const Record_142228a60* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142228a60

// @f4 0x142228a70
namespace f4m_142228a70 {
struct Record_142228a70
{
    unsigned char unknown[0x60];
    unsigned char value;
};

void FUN_142228a70(Record_142228a70* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142228a70

// @f4 0x142228a80
namespace f4m_142228a80 {
struct Record_142228a80
{
    unsigned char unknown[0x62];
    unsigned char value;
};

void FUN_142228a80(Record_142228a80* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142228a80

// @f4 0x142228a90
namespace f4m_142228a90 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class KeyboardEvent
{
public:
    enum { Flag_ShiftKey = 0x01 };

    void shiftKeySet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint16_t unk70;
    uint8_t flags;
};

// src: STRING "shiftKey" (property setter of the ActionScript class flash.events.KeyboardEvent)
void KeyboardEvent::shiftKeySet(const Value&, bool value)
{
    if (value)
        flags |= Flag_ShiftKey;
    else
        flags &= ~Flag_ShiftKey;
}

}
}
}
}
}
}   // namespace f4m_142228a90

// @f4 0x142228aa0
namespace f4m_142228aa0 {
struct Record_142228aa0
{
    unsigned char unknown[0x86];
    unsigned char value;
};

void FUN_142228aa0(Record_142228aa0* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142228aa0

// @f4 0x142228ab0
namespace f4m_142228ab0 {
struct Record_142228ab0
{
    unsigned char unknown[0x62];
    unsigned char value;
};

void FUN_142228ab0(Record_142228ab0* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142228ab0

// @f4 0x142228ac0
namespace f4m_142228ac0 {
struct Object_142228ac0 {
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
    uint64_t unk18;   
    uint64_t unk20;   
    uint64_t unk28;   
    uint64_t unk30;   
    uint64_t unk38;   
    uint64_t unk40;   
    uint64_t unk48;   
    uint64_t unk50;   
    uint64_t unk58;   
    uint64_t unk60;   
    uint64_t unk68;   
    uint64_t unk70;   
    uint64_t unk78;   
    double value;     
};

void FUN_142222850(Object_142228ac0* self);

void FUN_142228ac0(Object_142228ac0* self, double* out)
{
    FUN_142222850(self);
    double value = self->value;
    value *= 0.05;
    *out = value;
}
}   // namespace f4m_142228ac0

// @f4 0x142228b00
namespace f4m_142228b00 {
// src: PC_PDB_2019 0x142228b00 (function name, class names)
// src: PDB 1.10.155 (member names, parameter names, layouts)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value;

            namespace Instances
            {
                namespace fl_events
                {
                    class TouchEvent
                    {
                    public:
                        void sizeXSet(const Value& result, double value);

                    protected:
                        // src: PC_PDB_2019 0x142222850
                        void InitLocalCoords();

                        uint8_t unknown000[0x80];
                        double SizeX;
                    };

                    void TouchEvent::sizeXSet(const Value& result, double value)
                    {
                        InitLocalCoords();
                        SizeX = value * 20.0;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142228b00

// @f4 0x142228b40
namespace f4m_142228b40 {
struct StatValueHolder_142228b40 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint64_t unk30; 
    uint64_t unk38; 
    uint64_t unk40; 
    uint64_t unk48; 
    uint64_t unk50; 
    uint64_t unk58; 
    uint64_t unk60; 
    uint64_t unk68; 
    uint64_t unk70; 
    uint64_t unk78; 
    uint64_t unk80; 
    double value;   
};

void FUN_142222850(StatValueHolder_142228b40* self, double* out);

void FUN_142228b40(StatValueHolder_142228b40* self, double* out)
{
    FUN_142222850(self, out);
    *out = self->value * 0.05;
}
}   // namespace f4m_142228b40

// @f4 0x142228b80
namespace f4m_142228b80 {
namespace Scaleform {
template <class T> inline T PixelsToTwips(T x) { return T(x * 20); }
namespace GFx { namespace AS3 {
class Value;
namespace Instances { namespace fl_events {
class TouchEvent {
public:
    char pad[0x88];
    double SizeY;
    void sizeYSet(const Value& result, double value);
protected:
    void InitLocalCoords();
};
// src: PC_PDB_2019 0x142228b80
void TouchEvent::sizeYSet(const Value& result, double value)
{
    InitLocalCoords();
    SizeY = PixelsToTwips(value);
}
}}}}}
}   // namespace f4m_142228b80

// @f4 0x142228bc0
namespace f4m_142228bc0 {
struct Record_142228bc0
{
    unsigned char unknown[0x88];
    unsigned __int64 value;
};

void FUN_142228bc0(const Record_142228bc0* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_142228bc0

// @f4 0x142228bd0
namespace f4m_142228bd0 {
struct Source_142228bd0 { unsigned char unknown[0x10]; uint64_t value; };
struct Target_142228bd0 { unsigned char unknown[0x88]; uint64_t value; };

void FUN_142228bd0(Target_142228bd0* target, const Source_142228bd0* source)
{
    target->value = source->value;
}
}   // namespace f4m_142228bd0

// @f4 0x142228be0
namespace f4m_142228be0 {
struct Record_142228be0 { unsigned char unknown[0x78]; double value; };

void FUN_142228be0(const Record_142228be0* self, double* result)
{
    *result = self->value * 0.05;
}
}   // namespace f4m_142228be0

// @f4 0x142228d50
namespace f4m_142228d50 {
struct Record_142228d50 { unsigned char unknown[0x90]; double value; };

void FUN_142228d50(const Record_142228d50* self, double* result)
{
    *result = self->value * 0.05;
}
}   // namespace f4m_142228d50

// @f4 0x142228d70
namespace f4m_142228d70 {
struct Record_142228d70 { unsigned char unknown[0x80]; double value; };

void FUN_142228d70(const Record_142228d70* self, double* result)
{
    *result = self->value * 0.05;
}
}   // namespace f4m_142228d70

// @f4 0x142228ee0
namespace f4m_142228ee0 {
struct Record_142228ee0 { unsigned char unknown[0x98]; double value; };

void FUN_142228ee0(const Record_142228ee0* self, double* result)
{
    *result = self->value * 0.05;
}
}   // namespace f4m_142228ee0

// @f4 0x142228f00
namespace f4m_142228f00 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances { namespace fl { class Object; } }
class Value
{
public:
    enum { Kind_Mask = 0x1F, Kind_FirstObject = 12, Kind_LastObject = 15 };

    bool IsObject() const
    {
        const uint32_t kind = flags & Kind_Mask;
        return kind >= Kind_FirstObject && kind <= Kind_LastObject;
    }
    Instances::fl::Object* GetObject() const { return pObject; }

    uint32_t flags;
    uint64_t unk08;
    Instances::fl::Object* pObject;     // 0x10
    uint64_t unk18;
};

// Counted pointer to an ActionScript object.
template <class T>
class SPtr
{
public:
    SPtr& SetPtr(T* object);

    T* pObject;
};

namespace Instances {
namespace fl { class Object; }
namespace fl_events {

class AppLifecycleEvent
{
public:
    void statusGet(SPtr<fl::Object>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    Value status;
};

// src: STRING "status" (property getter of the ActionScript class flash.events.AppLifecycleEvent)
void AppLifecycleEvent::statusGet(SPtr<fl::Object>& result)
{
    if (status.IsObject())
        result.SetPtr(status.GetObject());
}

}
}
}
}
}
}   // namespace f4m_142228f00

// @f4 0x142228f20
namespace f4m_142228f20 {
struct Record_142228f20
{
    unsigned char unknown[0x5c];
    unsigned char value;
};

void FUN_142228f20(Record_142228f20* self)
{
    self->value |= 0x10;
}
}   // namespace f4m_142228f20

// @f4 0x142228f30
namespace f4m_142228f30 {
struct Record_142228f30
{
    unsigned char unknown[0x5c];
    unsigned char value;
};

void FUN_142228f30(Record_142228f30* self)
{
    self->value |= 8;
}
}   // namespace f4m_142228f30

// @f4 0x142228f40
namespace f4m_142228f40 {
void FUN_1422225d0(void* object, double* out);

struct DoubleValueObject_142228f40 {
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
    uint64_t unk18;   
    uint64_t unk20;   
    uint64_t unk28;   
    uint64_t unk30;   
    uint64_t unk38;   
    uint64_t unk40;   
    uint64_t unk48;   
    uint64_t unk50;   
    uint64_t unk58;   
    uint64_t unk60;   
    uint64_t unk68;   
    uint64_t unk70;   
    uint64_t unk78;   
    uint64_t unk80;   
    uint64_t unk88;   
    double value;     
};

void FUN_142228f40(DoubleValueObject_142228f40* object, double* out)
{
    FUN_1422225d0(object, out);
    *out = object->value * 0.05;
}
}   // namespace f4m_142228f40

// @f4 0x142228f80
namespace f4m_142228f80 {
struct Object_142228f80 {
    uint8_t unk00[0x90];                      
    double unk90;                             
};

void FUN_1422225d0(Object_142228f80* obj, uint32_t arg2, double value);

void FUN_142228f80(Object_142228f80* obj, uint32_t arg2, double value)
{
    FUN_1422225d0(obj, arg2, value);
    obj->unk90 = value * 20.0;
}
}   // namespace f4m_142228f80

// @f4 0x142228fc0
namespace f4m_142228fc0 {
// src: PC_PDB_2019 0x142228fc0 (function name, class names)
// src: PDB 1.10.155 (member names, parameter names, layouts)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            namespace Instances
            {
                namespace fl_events
                {
                    class PressAndTapGestureEvent
                    {
                    public:
                        void tapLocalYGet(double& result);

                    protected:
                        // src: PC_PDB_2019 0x1422225d0
                        void InitLocalCoords();

                        uint8_t unknown000[0x98];
                        double TapLocalY;
                    };

                    void PressAndTapGestureEvent::tapLocalYGet(double& result)
                    {
                        InitLocalCoords();
                        result = TapLocalY * 0.05;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142228fc0
