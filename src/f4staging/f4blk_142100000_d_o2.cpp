// src/f4staging/f4blk_142100000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>

// @f4 0x14210d040
namespace f4m_14210d040 {
namespace Scaleform
{
namespace Render
{
template <class T>
struct __declspec(align(16)) Matrix3x4
{
    T m[3][4];
};

template <class T>
struct __declspec(align(16)) Matrix4x4
{
    T m[4][4];
};

enum EdgeAAMode
{
    EdgeAA_Default = 0
};
}

struct ArrayDefaultPolicy
{
};

template <class T, int Size, class Policy>
struct ArrayCPP
{
    void* Data;
    unsigned __int64 Count;
    unsigned __int64 Capacity;

    ArrayCPP() : Data(nullptr), Count(0), Capacity(0)
    {
    }
};

namespace GFx
{
struct MemberValue;

class MemberValueSet : public Scaleform::ArrayCPP<MemberValue, 2, Scaleform::ArrayDefaultPolicy>
{
};

class Value
{
public:
    struct DisplayInfo
    {
        double X;
        double Y;
        double Rotation;
        double XScale;
        double YScale;
        double Alpha;
        double Z;
        double XRotation;
        double YRotation;
        double ZScale;
        double FOV;
        Scaleform::Render::Matrix3x4<float> ViewMatrix3D;
        Scaleform::Render::Matrix4x4<float> ProjectionMatrix3D;
        Scaleform::Render::EdgeAAMode EdgeAAMode;
        unsigned short VarsSet;
        bool Visible;

        void SetVarSet(unsigned short aFlags)
        {
            VarsSet |= aFlags;
        }

        DisplayInfo()
        {
            memset(&ViewMatrix3D, 0, sizeof(ViewMatrix3D));
            ViewMatrix3D.m[0][0] = 1.0f;
            ViewMatrix3D.m[1][1] = 1.0f;
            ViewMatrix3D.m[2][2] = 1.0f;
            memset(&ProjectionMatrix3D, 0, sizeof(ProjectionMatrix3D));
            ProjectionMatrix3D.m[0][0] = 1.0f;
            ProjectionMatrix3D.m[1][1] = 1.0f;
            ProjectionMatrix3D.m[2][2] = 1.0f;
            ProjectionMatrix3D.m[3][3] = 1.0f;
            VarsSet = 0;
        }
    };
};
}
}

struct BSStringPool
{
    struct Entry;
};

class BSFixedStringCS
{
public:
    BSFixedStringCS();
    BSFixedStringCS(const char* apString);

private:
    BSStringPool::Entry* pData;
};

class BSGFxDisplayObject
{
public:
    class DisplayObjectInit
    {
    public:
        Scaleform::GFx::Value::DisplayInfo initDisplayInfo;
        BSFixedStringCS symbolName;
        BSFixedStringCS instanceName;
        int depth;
        Scaleform::GFx::MemberValueSet initArgs;

        DisplayObjectInit(const char* apSymbolName);
    };
};

// src: PC_PDB_2019 0x14210d040
BSGFxDisplayObject::DisplayObjectInit::DisplayObjectInit(const char* apSymbolName)
    : symbolName(apSymbolName), depth(-1)
{
    initDisplayInfo.SetVarSet(0x60);
    initDisplayInfo.Alpha = 100.0;
    bool* pVisible = &initDisplayInfo.Visible;
    *pVisible = false;
    initDisplayInfo.SetVarSet(0x05);
    initDisplayInfo.Rotation = 0.0;
    initDisplayInfo.X = 0.0;
    initDisplayInfo.SetVarSet(0x02);
    initDisplayInfo.Y = 0.0;
}
}   // namespace f4m_14210d040

// @f4 0x14210d180
namespace f4m_14210d180 {
struct Member8
{
	char data[0x38];
};

struct Object
{
	void** pVtable;
	Member8 k8;
	unsigned __int64 u40;
	unsigned __int64 u48;
};
void FUN_1420f06d0(void* apThis);
extern void* DAT_142eb4ba8[];

Object* FUN_14210d180(Object* apThis)
{
	FUN_1420f06d0(&apThis->k8);
	apThis->pVtable = DAT_142eb4ba8;
	apThis->u40 = 0;
	apThis->u48 = 0;
	return apThis;
}
}   // namespace f4m_14210d180

// @f4 0x14210d1c0
namespace f4m_14210d1c0 {
// BSGFxDisplayObject constructor: installs its vtable and caches the "height" and
// "width" properties of the embedded object.  src: RTTI (??_7BSGFxDisplayObject@@6B@)
// and the property-name strings in the executable.
extern char DAT_142eb4ba8;

extern "C" void FUN_1420f0780(void* object);
extern "C" float FUN_1420f1020(void* object, const char* property);

struct BSGFxDisplayObject {
    void* vtable;      // +0x00
    char object[0x38]; // +0x08
    void* unk40;       // +0x40
    float width;       // +0x48
    float height;      // +0x4c

    BSGFxDisplayObject();
};

BSGFxDisplayObject::BSGFxDisplayObject()
{
    FUN_1420f0780(this->object);
    this->vtable = &DAT_142eb4ba8;
    this->unk40 = nullptr;
    float height = FUN_1420f1020(this->object, "height");
    float width = FUN_1420f1020(this->object, "width");
    this->height = height;
    this->width = width;
}
}   // namespace f4m_14210d1c0

// @f4 0x14210d240
namespace f4m_14210d240 {
extern "C" void FUN_1420f0840(void* self);
extern "C" float FUN_1420f1020(void* self, const char* name);
extern "C" void* DAT_142eb4ba8;

struct BSGFxDisplayObject_14210d240 {
    void* vtable;
    uint64_t unk08[7];
    uint64_t unk40;
    float width;
    float height;
};

extern "C" BSGFxDisplayObject_14210d240* FUN_14210d240(BSGFxDisplayObject_14210d240* self)
{
    FUN_1420f0840(&self->unk08[0]);
    self->vtable = &DAT_142eb4ba8;
    self->unk40 = 0;
    float height = FUN_1420f1020(&self->unk08[0], "height");
    float width = FUN_1420f1020(&self->unk08[0], "width");
    self->height = height;
    self->width = width;
    return self;
}
}   // namespace f4m_14210d240

// @f4 0x14210d2c0
namespace f4m_14210d2c0 {
extern "C" void FUN_1420f07f0(void* self);
extern "C" float FUN_1420f1020(void* self, const char* name);
extern "C" void* DAT_142eb4ba8;

struct BSGFxDisplayObject_14210d240 {
    void* vtable;
    uint64_t unk08[7];
    uint64_t unk40;
    float width;
    float height;
};

extern "C" BSGFxDisplayObject_14210d240* FUN_14210d2c0(BSGFxDisplayObject_14210d240* self)
{
    FUN_1420f07f0(&self->unk08[0]);
    self->vtable = &DAT_142eb4ba8;
    self->unk40 = 0;
    float height = FUN_1420f1020(&self->unk08[0], "height");
    float width = FUN_1420f1020(&self->unk08[0], "width");
    self->height = height;
    self->width = width;
    return self;
}
}   // namespace f4m_14210d2c0

// @f4 0x14210d340
namespace f4m_14210d340 {
extern const void* const DAT_142eb4ba8[];
extern const char DAT_142ca052c[];
extern const char DAT_142ca0504[];

struct BSGFxDisplayObject_14210d340
{
    const void* const* vtable;   
    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
    uint64_t unk20;              
    uint64_t unk28;              
    uint64_t unk30;              
    uint64_t unk38;              
    void* unk40;                 
    float width;                 
    float height;                
};

struct ValueHolder_14210d340
{
    void* unk00;                 
    uint32_t flags;              
    uint32_t unk0c;              
    void* unk10;                 
};

void* FUN_14210d4d0(void* out, void* source);
void FUN_1420f0780(void* target, void* value);
void FUN_1420b9c80(void* a, void* b, void* c);
float FUN_1420f1020(void* target, const char* name);

BSGFxDisplayObject_14210d340* FUN_14210d340(BSGFxDisplayObject_14210d340* object, void* source)
{
    ValueHolder_14210d340 holder;
    void* src = source;
    if (src != 0)
        src = (char*)src + 8;

    void* value = FUN_14210d4d0(&holder, src);
    FUN_1420f0780(&object->unk08, value);

    uint32_t flags = holder.flags;
    if ((uint8_t)((flags >> 6) & 1))
        FUN_1420b9c80(holder.unk00, &holder, holder.unk10);

    object->vtable = DAT_142eb4ba8;
    object->unk40 = source;

    float height = FUN_1420f1020(&object->unk08, DAT_142ca052c);
    float width = FUN_1420f1020(&object->unk08, DAT_142ca0504);

    object->height = height;
    object->width = width;
    return object;
}
}   // namespace f4m_14210d340

// @f4 0x14210d400
namespace f4m_14210d400 {
namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    class ObjectInterface
    {
    public:
        bool FUN_1420b1d20(void*, Value*, const char*, const Value*, size_t, bool) throw();
        void FUN_1420b9c80(Value*, void*) throw();
    };

    Value() throw() : interface(0), type(0) {}

    ~Value() throw()
    {
        if (IsManaged()) {
            interface->FUN_1420b9c80(this, data.object);
            interface = 0;
        }
        type = 0;
    }

    bool IsManaged() const throw() { return (type >> 6) & 1; }
    bool IsDisplayObject() const throw() { return (type & 0x8f) == 10; }

    void Invoke(const char* method, Value* result, const Value* args, size_t count) throw()
    {
        interface->FUN_1420b1d20(data.object, result, method, args, count, IsDisplayObject());
    }

    ObjectInterface* interface;
    unsigned type;
    union {
        void* object;
        int number;
    } data;
    void* extra;
};
}
}

struct Child_14210d400
{
    char pad0[8];
    char inner[1];
};

void FUN_140a01aa0(Scaleform::GFx::Value* value, const void* source) throw();

struct Display_14210d400
{
    char pad0[8];
    Scaleform::GFx::Value root;

    void FUN_14210d400(Child_14210d400* child);
};

void Display_14210d400::FUN_14210d400(Child_14210d400* child)
{
    Scaleform::GFx::Value result;
    Scaleform::GFx::Value arg;
    FUN_140a01aa0(&arg, child->inner);
    root.Invoke("removeChild", &result, &arg, 1);
}
}   // namespace f4m_14210d400

// @f4 0x14210d4d0
namespace f4m_14210d4d0 {
// src: PC_PDB_2019 0x14210d4d0 (declaration types; members are read and written at byte offsets)

bool FUN_142081630(uint8_t*, uint8_t*, uint8_t*, uint8_t*, uint8_t*, int32_t, uint8_t*);
bool FUN_1420ceef0(uint8_t*, uint8_t*, uint8_t*);
uint8_t* FUN_141b42900(uint8_t*);

uint8_t* FUN_14210d4d0(uint8_t* a0, uint8_t* a1, uint8_t* a2)
{
    uint16_t v0;
    uint8_t* r0;
    uint8_t* r1;
    uint16_t t2;
    uint64_t t3;
    uint64_t t4;
    bool r5;
    *(uint64_t*)(a0) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x8) = 0;
    r0 = FUN_141b42900((a2 + 0xe8));
    r1 = FUN_141b42900((a2 + 0xe0));
    FUN_142081630((uint8_t*)*(uint64_t*)(a1), (uint8_t*)*(uint64_t*)(a1 + 0x10), a0, r1, (uint8_t*)r0, (int32_t)*(uint32_t*)(a2 + 0xf0), (uint8_t*)(a2 + 0xf8));
    t2 = *(uint16_t*)(a2 + 0xd4);
    if (((uint16_t)0x0 != (uint16_t)((uint16_t)t2 & (uint16_t)0xfff))) {
        t3 = *(uint64_t*)(a0 + 0x10);
        t4 = *(uint64_t*)(a0);
        r5 = FUN_1420ceef0((uint8_t*)t4, (uint8_t*)t3, a2);
        v0 = (uint16_t)r5;
    } else {
        v0 = (uint16_t)((uint16_t)t2 & (uint16_t)0xfff);
    }
    return a0;
}
}   // namespace f4m_14210d4d0

// @f4 0x14210d590
namespace f4m_14210d590 {
class GFxObjectInterface;
void FUN_1420b9c80(GFxObjectInterface*, void* value, void* object) throw();
void FUN_14210d400(void* owner, void* child) throw();
void FUN_140a41b80(void* self) throw();

class GFxValue {
public:
    GFxValue() throw() {}
    ~GFxValue() throw()
    {
        if (IsManaged())
        {
            FUN_1420b9c80(interface, this, object);
            interface = 0;
        }
        type = 0;
    }

private:
    bool IsManaged() const { return (type >> 6) & 1; }
    GFxObjectInterface* interface;
    uint32_t type;
    void* object;
};

struct Member_140a41b80
{
    ~Member_140a41b80() throw() { FUN_140a41b80(this); }
    char data[0x18];
};

class BSGFxDisplayObject {
public:
    virtual ~BSGFxDisplayObject();
    GFxValue value;                 // 0x08
    char pad20[8];
    Member_140a41b80 member;        // 0x28
    void* owner;
};

BSGFxDisplayObject::~BSGFxDisplayObject()
{
    if (owner)
        FUN_14210d400(owner, this);
}
}   // namespace f4m_14210d590

// @f4 0x14210d600
namespace f4m_14210d600 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	char pad10[0x8];
	unsigned __int64 u18;
};

void FUN_1420af6f0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

void FUN_14210d600(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_1420af6f0(apThis->u8, apThis->u18, auiArg1, 0);
}
}   // namespace f4m_14210d600

// @f4 0x14210d620
namespace f4m_14210d620 {
void FUN_1420af6f0(void* target, void* context, void* value, bool flag);

// Reasoned: forwards the value to the target at 0x08 with the context at 0x18 (flag set).
struct FUN_14210d620_Owner
{
    void FUN_14210d620(void* value);

    uint64_t unk00;
    void*    target;  // 0x08
    uint64_t unk10;
    void*    context; // 0x18
};

void FUN_14210d620_Owner::FUN_14210d620(void* value)
{
    FUN_1420af6f0(target, context, value, true);
}
}   // namespace f4m_14210d620

// @f4 0x14210d640
namespace f4m_14210d640 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	char pad10[0x8];
	unsigned __int64 u18;
};

void FUN_1420af610(unsigned __int64, unsigned __int64, unsigned int, unsigned int);

void FUN_14210d640(Object* apThis, unsigned int auiArg1)
{
	FUN_1420af610(apThis->u8, apThis->u18, (unsigned int)auiArg1, 0);
}
}   // namespace f4m_14210d640

// @f4 0x14210d660
namespace f4m_14210d660 {
void FUN_1420af610(void* target, void* context, uint32_t value, bool flag);

// Reasoned: forwards the value to the target at 0x08 with the context at 0x18 (flag set).
struct FUN_14210d660_Owner
{
    void FUN_14210d660(uint32_t value);

    uint64_t unk00;
    void*    target;  // 0x08
    uint64_t unk10;
    void*    context; // 0x18
};

void FUN_14210d660_Owner::FUN_14210d660(uint32_t value)
{
    FUN_1420af610(target, context, value, true);
}
}   // namespace f4m_14210d660

// @f4 0x14210d680
namespace f4m_14210d680 {
extern "C" const char DAT_142c50118[];
extern "C" const char DAT_142d1a378[];

struct TextBuffer {
    void* data;
    uint32_t flags;
    uint32_t unk0C;
    void* owner;
};

struct TextSource {
    void* heap;
    uint32_t flags;
    uint32_t unk0C;
    void* context;
};

class TextSink {
public:
    bool FUN_14210d680(const char* text);

    uint64_t unk00;
    TextSource source;
};

void* FUN_1420f08d0(TextSource* source, TextBuffer* out, const char* text);
bool FUN_1420d05e0(void* heap, void* context, const char* tag, void* value, bool flag);
void FUN_1420b9c80(void* data, TextBuffer* buffer, void* owner);
bool FUN_1420d36c0(void* heap, void* context, const char* tag, int flags);

bool TextSink::FUN_14210d680(const char* text)
{
    if (text && *text) {
        TextSource* src = &source;
        TextBuffer buffer;
        void* converted = FUN_1420f08d0(src, &buffer, text);
        bool result = FUN_1420d05e0(src->heap, src->context, DAT_142d1a378, converted, (src->flags & 0x8f) == 0xa);
        if ((bool)((buffer.flags >> 6) & 1))
            FUN_1420b9c80(buffer.data, &buffer, buffer.owner);
        return result;
    }
    return FUN_1420d36c0(source.heap, source.context, DAT_142c50118, 0);
}
}   // namespace f4m_14210d680

// @f4 0x14210d730
namespace f4m_14210d730 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    unsigned char m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

struct Object3
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

struct StackObj30
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

void* FUN_1420b9c80(void*, void*, void*);
unsigned char FUN_1420d05e0(void*, void*, const char*, void*, unsigned char);
int FUN_1420d36c0(void*, void*, const char*, unsigned char);
void* FUN_1420f08d0(void*, void*, Object*);

int FUN_14210d730(Object2* apArg1, Object* apArg2)
{
    {
        StackObj30 tmp;
        if (apArg2 != 0 && apArg2->m0 != 0)
        {
            void* result = FUN_1420f08d0(&apArg1->m8, &tmp, apArg2);
            Object3* sub = (Object3*)&apArg1->m8;
            unsigned char result2 = FUN_1420d05e0(sub->m0, sub->m10, "htmlText", result, ((sub->m8 & 0x8f) == 0xa));
            if ((((uint8_t)(tmp.m8 >> 6) & 1)) != 0)
            {
                FUN_1420b9c80(tmp.m0, &tmp, tmp.m10);
            }
            return result2;
        }
    }
    return FUN_1420d36c0(apArg1->m8, apArg1->m18, " ", 1);
}
}   // namespace f4m_14210d730

// @f4 0x14210db50
namespace f4m_14210db50 {
struct Inner_14210db50
{
    uint8_t unk00[0x60];
    void* value; // 0x60
};

struct Object_14210db50
{
    void* FUN_14210db50() const;

    uint8_t unk00[0x18];
    Inner_14210db50* inner; // 0x18
};

// Returns the inner object's value.
void* Object_14210db50::FUN_14210db50() const
{
    return inner->value;
}
}   // namespace f4m_14210db50

// @f4 0x14210db60
namespace f4m_14210db60 {
uint64_t FUN_1421e59a0(uint64_t, uint64_t, uint64_t, uint64_t);

float FUN_14210db60(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x60);
    const uint64_t value3 = FUN_1421e59a0(value2, arg2, arg3, arg4);
    const float value4 = *reinterpret_cast<const float*>(value3 + 0xc);
    return value4;
}
}   // namespace f4m_14210db60

// @f4 0x14210db90
namespace f4m_14210db90 {
extern "C" float* FUN_1421e59a0(void* self);
extern "C" float DAT_142c48d60;

struct Node_14210db90 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    Node_14210db90* unk38;
};

struct Holder_14210db90 {
    uint64_t unk00[12];
    Node_14210db90* unk60;
};

struct Root_14210db90 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Holder_14210db90* unk18;
};

extern "C" float FUN_14210db90(Root_14210db90* self)
{
    float result = DAT_142c48d60;
    Node_14210db90* node = self->unk18->unk60;
    while (node != nullptr) {
        float* value = FUN_1421e59a0(node);
        node = node->unk38;
        result *= value[3];
    }
    return result;
}
}   // namespace f4m_14210db90

// @f4 0x14210dbe0
namespace f4m_14210dbe0 {
namespace Scaleform
{
namespace Render
{
template <typename T>
class __declspec(align(16)) Matrix3x4
{
public:
    Matrix3x4() { SetIdentity(); }
    void SetIdentity()
    {
        memset(this, 0, sizeof(*this));
        M[0][0] = 1;
        M[1][1] = 1;
        M[2][2] = 1;
    }
    T M[3][4];
};

template <typename T>
class __declspec(align(16)) Matrix4x4
{
public:
    Matrix4x4() { SetIdentity(); }
    void SetIdentity()
    {
        memset(this, 0, sizeof(*this));
        M[0][0] = 1;
        M[1][1] = 1;
        M[2][2] = 1;
        M[3][3] = 1;
    }
    T M[4][4];
};

typedef Matrix3x4<float> Matrix3F;
typedef Matrix4x4<float> Matrix4F;
}

namespace GFx
{
class Value
{
public:
    class DisplayInfo
    {
    public:
        DisplayInfo() : VarsSet(0) {}

        double X;
        double Y;
        double Rotation;
        double XScale;
        double YScale;
        double Alpha;
        bool Visible;
        double Z;
        double XRotation;
        double YRotation;
        double ZScale;
        double FOV;
        Render::Matrix3F ViewMatrix3D;          // +0x60
        Render::Matrix4F ProjectionMatrix3D;    // +0x90
        int EdgeAA;                             // +0xd0
        unsigned short VarsSet;                 // +0xd4
    };

    class ObjectInterface
    {
    public:
        bool GetDisplayInfo(void* pData, DisplayInfo* pInfo) const;
    };

    bool GetDisplayInfo(DisplayInfo* pInfo) const { return pObjectInterface->GetDisplayInfo(mValue.pData, pInfo); }

    ObjectInterface* pObjectInterface;
    int Type;
    union
    {
        void* pData;
        double NValue;
    } mValue;
};
}
}

class BSGFxObject : public Scaleform::GFx::Value
{
};

class BSGFxDisplayObject : public BSGFxObject
{
public:
    virtual ~BSGFxDisplayObject();
};

class BSGFxDisplayObjectScopedUpdate
{
public:
    BSGFxDisplayObjectScopedUpdate(BSGFxDisplayObject& arDisplayObject);

    BSGFxDisplayObject& RefDisplayObject;
    Scaleform::GFx::Value::DisplayInfo BeginningDisplayInfo;   // +0x10
    Scaleform::GFx::Value::DisplayInfo DisplayInfoUpdate;      // +0xf0
};

// src: PC_PDB_2019 0x14210dbe0
BSGFxDisplayObjectScopedUpdate::BSGFxDisplayObjectScopedUpdate(BSGFxDisplayObject& arDisplayObject)
    : RefDisplayObject(arDisplayObject)
{
    RefDisplayObject.GetDisplayInfo(&BeginningDisplayInfo);
}
}   // namespace f4m_14210dbe0

// @f4 0x14210dd70
namespace f4m_14210dd70 {
uint64_t FUN_1420ceef0(uint64_t, uint64_t, uint64_t);

void FUN_14210dd70(uint64_t arg1)
{
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(arg1 + 0x1c4);
    if (static_cast<uint16_t>(0) == (static_cast<uint16_t>(static_cast<uint32_t>(value1)) & static_cast<uint16_t>(0xfff))) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x18);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2 + 0x8);
    FUN_1420ceef0(value4, value3, (arg1 + 0xf0));
    return;
}
}   // namespace f4m_14210dd70

// @f4 0x14210de30
namespace f4m_14210de30 {
// The 1e-4f tolerance.  src: literal
extern "C" float DAT_142c4caf0;

// The magnitude of a float.  src: reasoned name
inline float Abs(float value)
{
    return value < 0.0f ? -value : value;
}

// The object whose cached value is updated.  src: reasoned name
struct CachedValueObject {
    uint8_t m_pad000[0x20];
    double m_dField20;    // +0x20
    uint8_t m_pad028[0xd8];
    double m_dField100;   // +0x100
    uint8_t m_pad108[0xbc];
    uint16_t m_uFlags1c4; // +0x1c4
};

// Updates the cached value when it changes by more than the tolerance.
// src: reasoned name
void FUN_14210de30(CachedValueObject* self, float value)
{
    if (Abs(value - (float)self->m_dField20) > DAT_142c4caf0) {
        self->m_uFlags1c4 |= 4;
        self->m_dField100 = value;
    }
}
}   // namespace f4m_14210de30

// @f4 0x14210dfb0
namespace f4m_14210dfb0 {
struct FUN_14210dfb0_Target
{
    uint8_t unk00[0x1c4];
    uint16_t unk1c4;
    uint8_t unk1c6;
};

extern "C" void FUN_14210dfb0(FUN_14210dfb0_Target* self, uint8_t val)
{
    if (val != self->unk00[0xe6])
    {
        self->unk1c4 |= 0x40;
        self->unk1c6 = val;
    }
}
}   // namespace f4m_14210dfb0

// @f4 0x14210dfd0
namespace f4m_14210dfd0 {
extern float DAT_142c48f30[];
extern float DAT_142c4caf0;

struct Object
{
    uint8_t unknown000[0x48];
    double value048;
    uint8_t unknown050[0xd8];
    double value128;
    uint8_t unknown130[0x94];
    uint16_t flags1c4;
};

void FUN_14210dfd0(Object* object, float secondValue)
{
    double firstValue = object->value048;
    float diff = secondValue - (float)firstValue;
    diff = diff < 0 ? -diff : diff;
    if (diff > DAT_142c4caf0)
    {
        object->flags1c4 |= 0x100;
        object->value128 = secondValue;
    }
}
}   // namespace f4m_14210dfd0
