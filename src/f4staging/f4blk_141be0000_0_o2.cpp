// src/f4staging/f4blk_141be0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <stddef.h>

// @f4 0x141be0000
namespace f4m_141be0000 {
// src: modding community (NiBinaryStream: Read is slot 5, the count so far at +8)
class CollisionBinaryStream {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);   // slot 5

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398)
struct CollisionStream {
    uint8_t unk000[0x398];
    CollisionBinaryStream* input;   // 398
};

// src: modding community (NiStreamLoadBinary, inlined)
template <class T>
inline void CollisionLoadBinary(CollisionStream& stream, T& value)
{
    CollisionBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

// src: Gamebryo (NiBoundingVolume: slot 6 gives its type)
class NiCollisionBound {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void* v06();
};

// src: RTTI (.?AVNiCollisionData@@); the fields this function loads
struct NiCollisionDataView {
    uint8_t unk00[0x30];
    uint32_t propagation;     // 30
    uint32_t collisionMode;   // 34
    NiCollisionBound* bound;  // 38
    void* boundType;          // 40
};

void FUN_142971c30(NiCollisionDataView* data, CollisionStream& stream);   // the base object's LoadBinary
NiCollisionBound* FUN_141bf3500(CollisionStream& stream);                 // NiBoundingVolume::CreateFromStream

// src: RTTI (slot 27 of NiCollisionData's vtable) and Gamebryo (NiCollisionData::LoadBinary): the base object, the
// propagation and collision modes, then (when flagged) the bounding volume.
void LoadBinary(NiCollisionDataView* data, CollisionStream& stream)
{
    FUN_142971c30(data, stream);
    CollisionLoadBinary(stream, data->propagation);
    CollisionLoadBinary(stream, data->collisionMode);
    bool hasBound;
    CollisionLoadBinary(stream, hasBound);
    if (hasBound) {
        data->bound = FUN_141bf3500(stream);
        data->boundType = data->bound->v06();
    }
}
}   // namespace f4m_141be0000

// @f4 0x141be00b0
namespace f4m_141be00b0 {
void FUN_142971c60();

void FUN_141be00b0(void)
{
    FUN_142971c60();
    return;
}
}   // namespace f4m_141be00b0

// @f4 0x141be00c0
namespace f4m_141be00c0 {
unsigned char FUN_142971ca0();

bool FUN_141be00c0()
{
    unsigned char result = FUN_142971ca0();
    return result != 0;
}
}   // namespace f4m_141be00c0

// @f4 0x141be00e0
namespace f4m_141be00e0 {
// Byte sink the stream writes to: slot 6 writes a block, position at 0x08.
class StreamWriter_141be00e0 {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual uint64_t Write(const void* buffer, uint32_t size);

    uint64_t unk08;
};

class Stream_141be00e0 {
public:
    uint64_t unk000, unk008, unk010, unk018;
    uint64_t unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058;
    uint64_t unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098;
    uint64_t unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8;
    uint64_t unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158;
    uint64_t unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198;
    uint64_t unk1a0, unk1a8, unk1b0, unk1b8;
    uint64_t unk1c0, unk1c8, unk1d0, unk1d8;
    uint64_t unk1e0, unk1e8, unk1f0, unk1f8;
    uint64_t unk200, unk208, unk210, unk218;
    uint64_t unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258;
    uint64_t unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298;
    uint64_t unk2a0, unk2a8, unk2b0, unk2b8;
    uint64_t unk2c0, unk2c8, unk2d0, unk2d8;
    uint64_t unk2e0, unk2e8, unk2f0, unk2f8;
    uint64_t unk300, unk308, unk310, unk318;
    uint64_t unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358;
    uint64_t unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398;
    StreamWriter_141be00e0* writer;
};

static inline void WriteBytes(Stream_141be00e0* stream, const void* buffer, uint32_t size)
{
    StreamWriter_141be00e0* writer = stream->writer;
    writer->unk08 += writer->Write(buffer, size);
}

class Child_141be00e0 {
public:
    virtual void Unk_00();
    virtual void Save(Stream_141be00e0* stream);
};

class NiCollisionData;
void FUN_142971cf0(NiCollisionData* data, Stream_141be00e0* stream);

class NiCollisionData {
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint32_t first;
    uint32_t second;
    Child_141be00e0* child;

    void FUN_141be00e0(Stream_141be00e0* stream);
};

void NiCollisionData::FUN_141be00e0(Stream_141be00e0* stream)
{
    FUN_142971cf0(this, stream);
    WriteBytes(stream, &first, 4);
    WriteBytes(stream, &second, 4);
    if (child) {
        { uint8_t present = 1; WriteBytes(stream, &present, 1); }
        child->Save(stream);
    } else { uint8_t present = 0; WriteBytes(stream, &present, 1); }
}
}   // namespace f4m_141be00e0

// @f4 0x141be01b0
namespace f4m_141be01b0 {
extern void* DAT_145c0a730;
struct TypeInfo
{
    void* vft;
    TypeInfo* m_04;
};

struct CollisionData
{
    virtual void unk00();
    virtual void unk04();
    virtual TypeInfo* unk08();
    virtual int unk0c();
    unsigned char baseReserved[8];
    int m_04;
    int m_08;
    int m_0c;
    int m_10;
    int m_14;
    int m_18;
    int m_1c;
    int m_20;
    int m_24;
    int m_28;
    CollisionData* m_2c;
    bool __thiscall FUN_142971d30(void* p);
    bool __thiscall FUN_141be01b0(CollisionData* other);
};

static CollisionData* AsCollisionData(CollisionData* other) {
 if(!other)return 0;
 TypeInfo* node=other->unk08();
 while(node){if(node==(TypeInfo*)&DAT_145c0a730)return other;node=node->m_04;}
 return 0;
}
bool CollisionData::FUN_141be01b0(CollisionData* other) {
 if(!FUN_142971d30(other))return false;
 if(!AsCollisionData(other))return false;
 if(other->m_28!=m_28)return false;
 if(other->m_24!=m_24)return false;
 CollisionData* a=other->m_2c;
 if(a && m_2c){int b=m_2c->unk0c();if(a->unk0c()!=b)return false;}
 else if(a!=m_2c)return false;
 return true;
}
}   // namespace f4m_141be01b0

// @f4 0x141be0310
namespace f4m_141be0310 {
class NiAVObject;

struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

extern NiPoint3 DAT_145c08da0;
extern const void* DAT_142e1bd98[];

struct NiCollisionData;

void FUN_142971d90(NiCollisionData* self, NiAVObject* sceneObject);

// NiCollisionData: an NiCollisionObject (0x18 bytes) with velocities, modes and bounding data.
struct NiCollisionData
{
    const void* const* vtable;
    uint32_t refCount;
    uint32_t unk0C;
    NiAVObject* sceneObject;
    NiPoint3 localVelocity;
    NiPoint3 worldVelocity;
    uint32_t propagationMode;
    uint32_t collisionMode;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    uint16_t unk70;
    uint16_t unk72;
    uint16_t unk74;
    uint8_t unk76;

    NiCollisionData* FUN_141be0310(NiAVObject* object);
};

NiCollisionData* NiCollisionData::FUN_141be0310(NiAVObject* object)
{
    FUN_142971d90(this, object);
    vtable = DAT_142e1bd98;
    unk60 = 0;
    unk68 = 0;
    unk70 = 0;
    localVelocity = DAT_145c08da0;
    worldVelocity = DAT_145c08da0;
    unk38 = 0;
    unk40 = 0;
    unk48 = 0;
    unk72 = 0;
    unk74 = 0;
    unk50 = 0;
    unk58 = 0;
    unk76 = 0;
    propagationMode = 2;
    collisionMode = 3;
    return this;
}
}   // namespace f4m_141be0310

// @f4 0x141be03c0
namespace f4m_141be03c0 {
// src: FNV nicollisiondata.cpp teardown; target layout and vtable binding.
extern const unsigned char DAT_142e1bd98[];
extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;void FUN_141b0f450(MemoryManager*,int*);
inline void FreeBuffer(void* data){if(DAT_1438cce00!=2)FUN_141b0f450(&DAT_1438cc980,&DAT_1438cce00);DAT_1438cc980.Deallocate(data,false);}
struct Child{virtual void slot0();virtual void slot1();virtual void Delete(unsigned);};struct Owner{virtual void Delete(unsigned);};
struct CollisionView{const void* vptr;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;Child* first;Child* second;Owner* third;void* field50;void* field58;void* buffer60;void* buffer68;void FUN_142971e20();void FUN_141be03c0();};
void CollisionView::FUN_141be03c0(){void* buffer=buffer60;vptr=DAT_142e1bd98;FreeBuffer(buffer);FreeBuffer(buffer68);if(first)first->Delete(1);if(second)second->Delete(1);if(third)third->Delete(1);third=0;FUN_142971e20();}
}   // namespace f4m_141be03c0

// @f4 0x141be04a0
namespace f4m_141be04a0 {
void FUN_142971e40();

void FUN_141be04a0(void)
{
    FUN_142971e40();
    return;
}
}   // namespace f4m_141be04a0

// @f4 0x141be04b0
namespace f4m_141be04b0 {
// Does nothing (an empty override or callback).
void FUN_141be04b0()
{
}
}   // namespace f4m_141be04b0

// @f4 0x141be04c0
namespace f4m_141be04c0 {
// Does nothing (an empty override or callback).
void FUN_141be04c0()
{
}
}   // namespace f4m_141be04c0

// @f4 0x141be04d0
namespace f4m_141be04d0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141be04d0 {
    uint8_t unk00[0x60];
    void* ptr60;
    uint8_t unk68[8];
    uint8_t b70;
};

extern "C" void FUN_141be04d0(Cls_141be04d0* self)
{
    void* p = self->ptr60;
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, p, false);
    self->ptr60 = nullptr;
    self->b70 = 0;
}
}   // namespace f4m_141be04d0

// @f4 0x141be0530
namespace f4m_141be0530 {
// Does nothing (an empty override or callback).
void FUN_141be0530()
{
}
}   // namespace f4m_141be0530

// @f4 0x141be0540
namespace f4m_141be0540 {
// Does nothing (an empty override or callback).
void FUN_141be0540()
{
}
}   // namespace f4m_141be0540

// @f4 0x141be0550
namespace f4m_141be0550 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void FUN_141b0f2e0(__int64, __int64, int);
void FUN_141b0f450(__int64, __int64);

// NiCollisionData  // src: PDB 1.10.155
struct NiCollisionData
{
    char base[0x18];
    float m_kLocalVelocity[3];
    float m_kWorldVelocity[3];
    int m_ePropagationMode;
    int m_eCollisionMode;
    void* m_pkModelABV;
    void* m_pkWorldABV;
    void* m_pkOBBRoot;
    void* m_pfnCollideCallback;
    void* m_pvCollideCallbackData;
    void* m_pkWorldVertex;
    void* m_pkWorldNormal;
    bool m_bWorldVerticesNeedUpdate;
    bool m_bWorldNormalsNeedUpdate;
    unsigned short m_usNumVertices;
    unsigned short m_usNumTriangles;
    bool m_bAuxCallbacks;
};

// NiCollisionData::DestroyWorldNormals  // src: PDB 1.10.155
void FUN_141be0550(NiCollisionData* self)
{
    void* worldNormal = self->m_pkWorldNormal;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450((__int64)DAT_1438cc980, (__int64)&DAT_1438cce00);
    FUN_141b0f2e0((__int64)DAT_1438cc980, (__int64)worldNormal, 0);
    self->m_pkWorldNormal = nullptr;
    self->m_bWorldNormalsNeedUpdate = false;
}
}   // namespace f4m_141be0550

// @f4 0x141be05b0
namespace f4m_141be05b0 {
extern "C" void* FUN_141bf3500(void* self);
extern "C" void FUN_141be0690(void* self, void* ptr);

struct Cls_141be05b0 {
    void* vtable;
    uint8_t unk08[0x28];
    uint32_t unk30;
};

struct Param_141be05b0 {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    void* unk18;
};

extern "C" void FUN_141be05b0(Cls_141be05b0* self, Param_141be05b0* param)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    void* arg = param->unk00;
    typedef void (*Fn)(void*, void*);
    Fn fn = reinterpret_cast<Fn>(vtbl[0x140 / 8]);
    fn(self, arg);
    self->unk30 = param->unk08;
    if (param->unk10 > 0) {
        void* p = FUN_141bf3500(param->unk18);
        FUN_141be0690(self, p);
    }
}
}   // namespace f4m_141be05b0

// @f4 0x141be0600
namespace f4m_141be0600 {
struct BoundingVolume;

struct NiCollisionData
{
    uint8_t collisionObjectState[0x30];
    uint32_t propagationMode;
    uint32_t collisionMode;
    BoundingVolume* volume;

    void FUN_141be0600(uint32_t version);

    void ConvertMode(uint32_t mode)
    {
        BoundingVolume* bounds = volume;
        propagationMode = mode;
        collisionMode = bounds ? 2 : 0;
    }
};

void NiCollisionData::FUN_141be0600(uint32_t version)
{
    if (version < 0x0a000106)
    {
        switch (propagationMode)
        {
        case 0:
            ConvertMode(3);
            return;
        case 1:
            propagationMode = 3;
            return;
        case 2:
            ConvertMode(0);
            return;
        case 3:
            ConvertMode(2);
            return;
        case 4:
            propagationMode = 2;
            return;
        }
    }
}
}   // namespace f4m_141be0600

// @f4 0x141be0690
namespace f4m_141be0690 {
struct NiBoundingVolume
{
    virtual void v0();
    virtual void v1();
    virtual void v2(int);
    virtual void v3();
    virtual void v4();
    virtual void v5(NiBoundingVolume*, void*);
    virtual NiBoundingVolume* v6();
};

struct CollisionTarget
{
    uintptr_t unk00, unk08, unk10, unk18;
    uintptr_t unk20, unk28, unk30, unk38;
    uintptr_t unk40, unk48, unk50, unk58;
    uintptr_t unk60, unk68, unk70;
};

struct NiCollisionData
{
    uintptr_t unk00, unk08;
    CollisionTarget* target;
    uintptr_t unk18, unk20, unk28, unk30;
    NiBoundingVolume* modelVolume;
    NiBoundingVolume* worldVolume;
    void SetBoundingVolume(NiBoundingVolume* volume);
};

// src: Fallout New Vegas NiCollisionData::SetBoundingVolume twin.
void NiCollisionData::SetBoundingVolume(NiBoundingVolume* volume)
{
    if (modelVolume)
        modelVolume->v2(1);
    if (worldVolume)
        worldVolume->v2(1);
    modelVolume = volume;
    if (volume)
    {
        worldVolume = volume->v6();
        if (target)
            worldVolume->v5(modelVolume, &target->unk70);
    }
    else
    {
        worldVolume = 0;
    }
}
}   // namespace f4m_141be0690

// @f4 0x141be0720
namespace f4m_141be0720 {
struct Vec3 {
    float x;
    float y;
    float z;

    Vec3() {}
    Vec3(const Vec3& o) : x(o.x), y(o.y), z(o.z) {}
    Vec3& operator=(const Vec3& o) { x = o.x; y = o.y; z = o.z; return *this; }
};

struct Pair;

typedef int (*CallbackFn)(Pair*);

struct SubObj {
    uint8_t pad00[0x50];
    CallbackFn fn;
};

struct Node {
    uint8_t pad00[0x100];
    SubObj* sub;
};

struct Pair {
    Node* objA;
    Node* objB;
    Node* colA;
    Node* colB;
    uint8_t pad20[0x10];
    Vec3 vecA;
    Vec3 vecB;
    void* ptrA;
    void* ptrB;
};

class Handler {
public:
    int FUN_141be0720(Pair* pair, uint32_t a, uint32_t b);

    uint8_t pad00[0x76];
    uint8_t flag76;
};

int Handler::FUN_141be0720(Pair* pair, uint32_t a, uint32_t b)
{
    int res1 = 0;
    int res2 = 0;
    bool run = true;

    if (!flag76 && (a <= 1 || b <= 1)) {
        run = false;
    } else {
        if (pair->colA) {
            SubObj* sub = pair->colA->sub;
            if (sub) {
                CallbackFn fn = sub->fn;
                if (fn) {
                    res1 = fn(pair);
                } else if (pair->objA) {
                    SubObj* objSub = pair->objA->sub;
                    if (objSub) {
                        CallbackFn objFn = objSub->fn;
                        if (objFn) {
                            res1 = objFn(pair);
                        }
                    }
                }
            }
        }
    }

    Node* oldObjA = pair->objA;
    Node* oldObjB = pair->objB;
    Node* oldColA = pair->colA;
    Node* oldColB = pair->colB;
    Vec3 oldVecA = pair->vecA;
    Vec3 oldVecB = pair->vecB;
    void* oldPtrA = pair->ptrA;
    void* oldPtrB = pair->ptrB;

    pair->ptrA = oldPtrB;
    pair->ptrB = oldPtrA;
    pair->vecA = oldVecB;
    pair->vecB = oldVecA;
    pair->colA = oldColB;
    pair->colB = oldColA;
    pair->objA = oldObjB;
    pair->objB = oldObjA;

    if (run) {
        if (pair->colA) {
            SubObj* sub = pair->colA->sub;
            if (sub) {
                CallbackFn fn = sub->fn;
                if (fn) {
                    res2 = fn(pair);
                } else if (pair->objA) {
                    SubObj* objSub = pair->objA->sub;
                    if (objSub) {
                        CallbackFn objFn = objSub->fn;
                        if (objFn) {
                            res2 = objFn(pair);
                        }
                    }
                }
            }
        }
    }

    pair->ptrA = oldPtrA;
    pair->ptrB = oldPtrB;
    pair->vecA = oldVecA;
    pair->vecB = oldVecB;
    pair->colA = oldColA;
    pair->colB = oldColB;
    pair->objA = oldObjA;
    pair->objB = oldObjB;

    if (res1 == 0 && res2 == 0) {
        return 0;
    }
    if (res1 == 1 || res2 == 1) {
        return 1;
    }
    return 2;
}
}   // namespace f4m_141be0720

// @f4 0x141be0930
namespace f4m_141be0930 {
struct Object_141be0930 {
    char unk00[0x76];
    bool forced;  // 76
};

// src: reasoned; 1 when forced or when both counts exceed 1. Name unknown.
int FUN_141be0930(const Object_141be0930* object, unsigned int width, unsigned int height)
{
    return object->forced || (width > 1 && height > 1);
}
}   // namespace f4m_141be0930

// @f4 0x141be0950
namespace f4m_141be0950 {
extern bool DAT_145c0a728;
struct Point{float x,y,z;Point(){}Point(float a,float b,float c):x(a),y(b),z(c){}Point& operator=(const Point& p){x=p.x;y=p.y;z=p.z;return *this;} Point& operator+=(const Point& p){x+=p.x;y+=p.y;z+=p.z;return *this;}};
struct Matrix{float m00,m01,m02,m03,m10,m11,m12,m13,m20,m21,m22,m23;Point operator*(const Point& p)const{return Point(p.x*m00+p.y*m10+p.z*m20,p.x*m01+p.y*m11+p.z*m21,p.x*m02+p.y*m12+p.z*m22);}};
struct Collision;
struct Object{void* vtable;void* field08;void* field10;void* field18;void* field20;Object* parent;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;Matrix world;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;Collision* collision;};
struct Target{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void Update(void*,const Matrix&);};
struct Collision{void* vtable;void* field08;Object* scene;Point localVelocity;Point worldVelocity;void* field30;void* collision;Target* target;void* field48;void* field50;void* field58;void* field60;void* field68;bool flag70,flag71;Object* FUN_141be0f00(Object*);void FUN_141be0950(Object*);};
void Collision::FUN_141be0950(Object*){
 if(collision)target->Update(collision,scene->world);
 if(DAT_145c0a728){Object* parent=scene->parent;if(parent){Collision* data=0;
 if(scene){Object* node=scene->parent;if(node){if(!node->collision)node=FUN_141be0f00(node);if(node)data=node->collision;}}
 if(data){worldVelocity=parent->world*localVelocity;worldVelocity+=data->worldVelocity;}else worldVelocity=parent->world*localVelocity;
 }else worldVelocity=localVelocity;}
 flag71=flag70=true;
}
}   // namespace f4m_141be0950

// @f4 0x141be0b50
namespace f4m_141be0b50 {
// Does nothing (an empty override or callback).
void FUN_141be0b50()
{
}
}   // namespace f4m_141be0b50

// @f4 0x141be0b60
namespace f4m_141be0b60 {
class Object_141be0b60 {
public:
    virtual void DeletingDestructor(unsigned int flags);
};

struct Owner_141be0b60 {
    char unk00[0x48];
    Object_141be0b60* object;  // 48
};

// src: reasoned; deletes the owned object and clears the pointer. Name unknown.
void FUN_141be0b60(Owner_141be0b60* owner)
{
    if (owner->object) {
        owner->object->DeletingDestructor(1);
    }
    owner->object = 0;
}
}   // namespace f4m_141be0b60

// @f4 0x141be0b90
namespace f4m_141be0b90 {
struct Vec3i_141be0b90
{
    uint32_t x, y, z;
};

struct Shape_141be0b90
{
    virtual void v00();
    virtual void Process(Shape_141be0b90* other, void* p3, void* xform, uint32_t a, uint32_t b);
    float scale;                      // 0x08
    char pad0c[0x10];
    Vec3i_141be0b90 dir;              // 0x1c
};

struct Body_141be0b90
{
    char pad00[0x10];
    char* xform;                      // 0x10
    char pad18[0xc];
    Vec3i_141be0b90 dir;              // 0x24
    char pad30[0x18];
    Shape_141be0b90* shape;           // 0x48

    void FUN_141be0b90(float scale, Body_141be0b90* other, void* p3, char* xform2, uint32_t a, uint32_t b);
};

void FUN_141bf3b20(Shape_141be0b90* shape, void* xform);

void Body_141be0b90::FUN_141be0b90(float s, Body_141be0b90* other, void* p3, char* xform2, uint32_t a, uint32_t b)
{
    Shape_141be0b90* shapeA = shape;
    char* worldA = xform + 0x70;
    shapeA->scale = s;
    shapeA->dir = dir;
    FUN_141bf3b20(shapeA, worldA);
    Shape_141be0b90* shapeB = other->shape;
    char* worldB = xform2 + 0x70;
    shapeB->scale = s;
    shapeB->dir = other->dir;
    FUN_141bf3b20(shapeB, worldB);
    shape->Process(other->shape, p3, xform2, a, b);
}
}   // namespace f4m_141be0b90

// @f4 0x141be0c50
namespace f4m_141be0c50 {
struct Shape {
    uint8_t unk00[8];
    float radius;
    uint8_t unk0c[0x10];
    float x;
    float y;
    float z;
};

struct Body {
    uint8_t unk00[0x70];
    uint8_t transform[0x10];
};

void FUN_141bf3b20(Shape* shape, void* transform);

class Collector {
public:
    virtual void v00();
    virtual void v01();
    virtual void Collide(Shape* other, void* c, void* d, void* e, Body* f, uint32_t g, uint32_t h, void* i);
};

struct Collidable {
    uint8_t unk00[0x10];
    Body* body;
    uint8_t unk18[0xc];
    float x;
    float y;
    float z;
    uint8_t unk30[0x18];
    Shape* shape;
};

// Prepares both shapes and runs the collector.
void FUN_141be0c50(Collidable* first, float radius, Collidable* second, void* c, void* d, void* e, Body* body, uint32_t g, uint32_t h, void* i) {
    Shape* shape = first->shape;
    void* transform = first->body->transform;
    shape->radius = radius;
    shape->x = first->x;
    shape->y = first->y;
    shape->z = first->z;
    FUN_141bf3b20(shape, transform);
    shape = second->shape;
    shape->radius = radius;
    shape->x = second->x;
    shape->y = second->y;
    shape->z = second->z;
    FUN_141bf3b20(shape, body->transform);
    reinterpret_cast<Collector*>(first->shape)->Collide(second->shape, c, d, e, body, g, h, i);
}
}   // namespace f4m_141be0c50

// @f4 0x141be0d40
namespace f4m_141be0d40 {
// Always false (a trivial override).
bool FUN_141be0d40()
{
    return false;
}
}   // namespace f4m_141be0d40

// @f4 0x141be0d50
namespace f4m_141be0d50 {
// src: PC_PDB_2019 0x141be0d50

class NiCollisionData;

class NiAVObject
{
public:
    uint8_t unk000[0x100];
    NiCollisionData* m_spCollisionObject;   // +0x100
};

class NiCollisionData
{
public:
    enum CollisionMode
    {
        USE_OBB = 0,
        USE_TRI = 1,
        USE_ABV = 2,
        NOTEST = 3,
        USE_NIBOUND = 4
    };

    enum CollisionTest
    {
        OBB_OBB = 0,
        OBB_TRI = 1,
        OBB_ABV = 2,
        OBB_NIBOUND = 3,
        TRI_TRI = 4,
        TRI_ABV = 5,
        TRI_NIBOUND = 6,
        ABV_ABV = 7,
        ABV_NIBOUND = 8,
        NIBOUND_NIBOUND = 9,
        NOTEST_NOTEST = 10
    };

    uint8_t unk00[0x34];
    CollisionMode m_eCollisionMode;     // +0x34

    static CollisionTest GetCollisionTestType(NiAVObject* pkObj1, NiAVObject* pkObj2);
};

NiCollisionData::CollisionTest NiCollisionData::GetCollisionTestType(NiAVObject* pkObj1, NiAVObject* pkObj2)
{
    int iMode1 = pkObj1->m_spCollisionObject->m_eCollisionMode;
    int iMode2 = pkObj2->m_spCollisionObject->m_eCollisionMode;

    if (iMode1 == NOTEST || iMode2 == NOTEST)
        return NOTEST_NOTEST;

    if (iMode2 < iMode1)
    {
        int iTemp = iMode1;
        iMode1 = iMode2;
        iMode2 = iTemp;
    }

    switch (static_cast<unsigned int>(iMode1 * 5 + iMode2))
    {
    case USE_OBB * 5 + USE_TRI:         return OBB_TRI;
    case USE_OBB * 5 + USE_ABV:         return OBB_ABV;
    case USE_OBB * 5 + USE_NIBOUND:     return OBB_NIBOUND;
    case USE_TRI * 5 + USE_TRI:         return TRI_TRI;
    case USE_TRI * 5 + USE_ABV:         return TRI_ABV;
    case USE_TRI * 5 + USE_NIBOUND:     return TRI_NIBOUND;
    case USE_ABV * 5 + USE_ABV:         return ABV_ABV;
    case USE_ABV * 5 + USE_NIBOUND:     return ABV_NIBOUND;
    case USE_NIBOUND * 5 + USE_NIBOUND: return NIBOUND_NIBOUND;
    case USE_OBB * 5 + USE_OBB:         return OBB_OBB;
    }
    return OBB_OBB;
}
}   // namespace f4m_141be0d50

// @f4 0x141be0e50
namespace f4m_141be0e50 {
// NiCollisionObject::NiCollisionObject  // src: PDB 1.10.155
extern void FUN_142971d90(void* pThis, void* pArg);

extern const unsigned char DAT_142e1bd98[];
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

// NiCollisionData  // src: PDB 1.10.155
struct NiCollisionData
{
    const unsigned char* vftable;            // 0x00
    unsigned char m_pad08[0x10];             // 0x08
    NiPoint3 m_kLocalVelocity;               // 0x18
    NiPoint3 m_kWorldVelocity;               // 0x24
    int m_ePropagationMode;                  // 0x30
    int m_eCollisionMode;                    // 0x34
    void* m_pkModelABV;                      // 0x38
    void* m_pkWorldABV;                      // 0x40
    void* m_pkOBBRoot;                       // 0x48
    void* m_pfnCollideCallback;              // 0x50
    void* m_pvCollideCallbackData;           // 0x58
    NiPoint3* m_pkWorldVertex;               // 0x60
    NiPoint3* m_pkWorldNormal;               // 0x68
    bool m_bWorldVerticesNeedUpdate;         // 0x70
    bool m_bWorldNormalsNeedUpdate;          // 0x71
    unsigned short m_usNumVertices;          // 0x72
    unsigned short m_usNumTriangles;         // 0x74
    bool m_bAuxCallbacks;                    // 0x76
};

// NiCollisionData::NiCollisionData  // src: PDB 1.10.155
NiCollisionData* FUN_141be0e50(NiCollisionData* pThis)
{
    FUN_142971d90(pThis, nullptr);
    pThis->vftable = DAT_142e1bd98;
    pThis->m_pkWorldVertex = nullptr;
    pThis->m_pkWorldNormal = nullptr;
    pThis->m_bWorldVerticesNeedUpdate = false;
    pThis->m_bWorldNormalsNeedUpdate = false;
    NiPoint3* localVelocity = &pThis->m_kLocalVelocity;
    localVelocity->x = DAT_145c08da0;
    localVelocity->y = DAT_145c08da4;
    localVelocity->z = DAT_145c08da8;
    NiPoint3* worldVelocity = &pThis->m_kWorldVelocity;
    worldVelocity->x = DAT_145c08da0;
    worldVelocity->y = DAT_145c08da4;
    worldVelocity->z = DAT_145c08da8;
    pThis->m_pkModelABV = nullptr;
    pThis->m_pkWorldABV = nullptr;
    pThis->m_pkOBBRoot = nullptr;
    pThis->m_usNumVertices = 0;
    pThis->m_usNumTriangles = 0;
    pThis->m_pfnCollideCallback = nullptr;
    pThis->m_pvCollideCallbackData = nullptr;
    pThis->m_bAuxCallbacks = false;
    pThis->m_ePropagationMode = 2;
    pThis->m_eCollisionMode = 3;
    return pThis;
}
}   // namespace f4m_141be0e50

// @f4 0x141be0f00
namespace f4m_141be0f00 {
struct Node
{
    uint8_t unknown000[0x28];
    Node* unknown028;
    uint8_t unknown030[0xd0];
    void* unknown100;
};

Node* FUN_141be0f00(void* context, Node* object)
{
    if (object == nullptr)
        return nullptr;
    do
    {
        object = object->unknown028;
        if (object == nullptr)
            return nullptr;
    } while (object->unknown100 == nullptr);
    return object;
}
}   // namespace f4m_141be0f00

// @f4 0x141be0f30
namespace f4m_141be0f30 {
// Does nothing (an empty override or callback).
void FUN_141be0f30()
{
}
}   // namespace f4m_141be0f30

// @f4 0x141be0f40
namespace f4m_141be0f40 {
void FUN_141be0280();

void FUN_141be0f40(void)
{
    FUN_141be0280();
    return;
}
}   // namespace f4m_141be0f40

// @f4 0x141be0f50
namespace f4m_141be0f50 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 iPos;
};

void FUN_141be0f50(Stream* apThis, void* apValue)
{
	apThis->iPos += apThis->Read(apValue, 4);
}
}   // namespace f4m_141be0f50

// @f4 0x141be0f70
namespace f4m_141be0f70 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 iPos;
};

void FUN_141be0f70(Stream* apThis, void* apValue)
{
	apThis->iPos += apThis->Read(apValue, 4);
}
}   // namespace f4m_141be0f70

// @f4 0x141be0f90
namespace f4m_141be0f90 {
struct PositionTrackingStream141be0f90 {
    typedef size_t (*Transfer)(PositionTrackingStream141be0f90*, void*, size_t);

    const Transfer* dispatch;
    size_t position;
};

// src: reasoned name from transferring four bytes and advancing by the actual transfer count.
void TransferStreamWord_141be0f90(PositionTrackingStream141be0f90* stream, void* buffer)
{
    const size_t transferred = stream->dispatch[6](stream, buffer, 4);
    stream->position += transferred;
}
}   // namespace f4m_141be0f90

// @f4 0x141be0fb0
namespace f4m_141be0fb0 {
struct PositionTrackingStream141be0fb0 {
    typedef size_t (*Transfer)(PositionTrackingStream141be0fb0*, void*, size_t);

    const Transfer* dispatch;
    size_t position;
};

// src: reasoned name from transferring four bytes and advancing by the actual transfer count.
void TransferStreamWord_141be0fb0(PositionTrackingStream141be0fb0* stream, void* buffer)
{
    const size_t transferred = stream->dispatch[6](stream, buffer, 4);
    stream->position += transferred;
}
}   // namespace f4m_141be0fb0

// @f4 0x141be0fd0
namespace f4m_141be0fd0 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;
};

// The reader's stream sits at +0x398.  src: reasoned name
struct Reader {
    char unknown000[0x398];
    Stream* stream;

    void FUN_141be0fd0(void* buffer);
};

// Reads 4 bytes and moves the stream on by what was read.
void Reader::FUN_141be0fd0(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 4);
}
}   // namespace f4m_141be0fd0
