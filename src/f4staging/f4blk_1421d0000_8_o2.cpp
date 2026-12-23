// src/f4staging/f4blk_1421d0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <stdarg.h>
#include <new>
#include <string.h>

// @f4 0x1421d80a0
namespace f4m_1421d80a0 {
struct Obj_1421d80a0
{
    char pad[56];
    int f;
    int FUN_1421d80a0();
};

int Obj_1421d80a0::FUN_1421d80a0()
{
    return f;
}
}   // namespace f4m_1421d80a0

// @f4 0x1421d80b0
namespace f4m_1421d80b0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
};


void FUN_1421d80b0(Object* apArg1)
{
    apArg1->m10->vf3();
}
}   // namespace f4m_1421d80b0

// @f4 0x1421d80c0
namespace f4m_1421d80c0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
};


void FUN_1421d80c0(Object* apArg1)
{
    apArg1->m58->vf3();
}
}   // namespace f4m_1421d80c0

// @f4 0x1421d80d0
namespace f4m_1421d80d0 {
uint32_t FUN_1421d80d0(int64_t argument1,uint64_t argument2,int argument3)
{
  return *(uint32_t *)
          (*(int64_t *)(argument1 + 0x40) +
          (uint64_t)
          (uint32_t)(*(int *)(*(int64_t *)(argument1 + 0x28) + 4 + (argument2 & 0xffffffff) * 0x14) +
                argument3) * 4);
}
}   // namespace f4m_1421d80d0

// @f4 0x1421d80f0
namespace f4m_1421d80f0 {
namespace Scaleform {
namespace Render {
template <class T, unsigned PageShift, unsigned InitialPageCount>
class ArrayPaged {
public:
    const T& operator[](size_t index) const
    {
        return Pages[index >> PageShift][index & ((1u << PageShift) - 1)];
    }

private:
    void* pHeap;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;
};

class StrokeSorter {
public:
    struct VertexType {
        float x;
        float y;
        unsigned int Dist;
        unsigned int SegType;
    };

    const VertexType& GetVertex(unsigned int pathIdx, unsigned int vertexIdx) const;

private:
    struct PathType {
        unsigned int Start;
        unsigned int CountAndFlags;

        unsigned int GetCount() const { return CountAndFlags & 0x0fffffffu; }
    };

    unsigned char sourceGeometry[0x78];
    ArrayPaged<VertexType, 4, 16> OutVertices;
    ArrayPaged<PathType, 4, 16> OutPaths;
};

// src: PC_PDB_2019 0x1421d80f0
const StrokeSorter::VertexType& StrokeSorter::GetVertex(unsigned int pathIdx,
                                                       unsigned int vertexIdx) const
{
    const PathType& path = OutPaths[pathIdx];
    const unsigned int count = path.GetCount();
    if (vertexIdx >= count)
        vertexIdx -= count;
    return OutVertices[path.Start + vertexIdx];
}
}
}
}   // namespace f4m_1421d80f0

// @f4 0x1421d8140
namespace f4m_1421d8140 {
int64_t FUN_1421d8140(int64_t argument1,uint32_t argument2)
{
  return *(int64_t *)(*(int64_t *)(argument1 + 0x28) + (uint64_t)(argument2 >> 4) * 8) +
         (uint64_t)(argument2 & 0xf) * 8;
}
}   // namespace f4m_1421d8140

// @f4 0x1421d8160
namespace f4m_1421d8160 {
// src: PC_PDB_2019 0x1421d8160

namespace Scaleform
{
    namespace Render
    {
        // The nine-grid tessellator; only the vertex count is read here.
        class Scale9GridTess
        {
        public:
            unsigned int GetVertexCount() const;

        private:
            uint8_t m_vertices[0x180];
            unsigned int VerCount;
        };

        // src: PC_PDB_2019 0x1421d8160
        unsigned int Scale9GridTess::GetVertexCount() const
        {
            return VerCount;
        }
    }
}
}   // namespace f4m_1421d8160

// @f4 0x1421d8170
namespace f4m_1421d8170 {
uint32_t FUN_1421d8170(int64_t argument1,uint32_t argument2)
{
  return *(uint32_t *)(*(int64_t *)(*(int64_t *)(argument1 + 0xc0) + (uint64_t)(argument2 >> 4) * 8) + 4
                  + (uint64_t)(argument2 & 0xf) * 8) & 0xfffffff;
}
}   // namespace f4m_1421d8170

// @f4 0x1421d81a0
namespace f4m_1421d81a0 {
// src: PC_PDB_2019 0x1421d81a0

namespace Scaleform { namespace Render {

struct Image9GridVertex
{
    float x;
    float y;
    float u;
    float v;
};

struct Scale9GridTess
{
    Image9GridVertex Vertices[24];  // 0x000, 384 bytes
    unsigned int VerCount;          // 0x180
    unsigned int unk184;            // 0x184
    unsigned short Indices[72];     // 0x188
    unsigned int unk230;            // 0x230
    unsigned int unk234;            // 0x234
    unsigned int unk238;            // 0x238

    Image9GridVertex* FUN_1421d81a0();
};

Image9GridVertex* Scale9GridTess::FUN_1421d81a0()
{
    return &Vertices[0];
}

} }
}   // namespace f4m_1421d81a0

// @f4 0x1421d81b0
namespace f4m_1421d81b0 {
namespace Scaleform { namespace Render {
template<class T> class Matrix2x4 { public: T data[2][4]; };
class MeshBase { public: unsigned __int64 prefix[14]; Matrix2x4<float> ViewMatrix; const Matrix2x4<float>& GetViewMatrix() const; };
// src: PC_PDB_2019 0x1421d81b0
const Matrix2x4<float>& MeshBase::GetViewMatrix() const { return ViewMatrix; }
} }
}   // namespace f4m_1421d81b0

// @f4 0x1421d81c0
namespace f4m_1421d81c0 {
// src: PC_PDB_2019 0x1421d81c0

namespace Scaleform
{
namespace Render
{

enum WrapMode
{
    WrapMode_Stretch = 0,
    WrapMode_Repeat  = 1
};

struct ImageFillMode
{
    WrapMode GetWrapMode() const;

    unsigned char Fill;   // 0x00
};

WrapMode ImageFillMode::GetWrapMode() const
{
    return (WrapMode)(Fill & WrapMode_Repeat);
}

}   // namespace Render
}   // namespace Scaleform
}   // namespace f4m_1421d81c0

// @f4 0x1421d81d0
namespace f4m_1421d81d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void FUN_14236c520(void*);

void FUN_1421d81d0(Object* apArg1)
{
    FUN_14236c520(apArg1->m8);
}
}   // namespace f4m_1421d81d0

// @f4 0x1421d81e0
namespace f4m_1421d81e0 {
struct Vec2Holder_1421d81e0
{
    float x;
    float y;
    float z;
    float w;
    float v;
};

struct Holder_1421d81e0
{
    void* unk00;
    Vec2Holder_1421d81e0* vec;
};

float FUN_1421d81e0(Holder_1421d81e0* holder)
{
    Vec2Holder_1421d81e0* v = holder->vec;
    return sqrtf(v->x * v->x + v->v * v->v);
}
}   // namespace f4m_1421d81e0

// @f4 0x1421d8200
namespace f4m_1421d8200 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void FUN_14236c5c0(void*);

void FUN_1421d8200(Object* apArg1)
{
    FUN_14236c5c0(apArg1->m8);
}
}   // namespace f4m_1421d8200

// @f4 0x1421d8210
namespace f4m_1421d8210 {
struct Vec2Holder_1421d8210
{
    float unk00;    
    float x;        
    float unk08;    
    float unk0c;    
    float unk10;    
    float y;        
};

struct Holder_1421d8210
{
    void* unk00;                    
    Vec2Holder_1421d8210* vec;      
};

float FUN_1421d8210(Holder_1421d8210* holder)
{
    Vec2Holder_1421d8210* vec = holder->vec;
    return sqrtf(vec->x * vec->x + vec->y * vec->y);
}
}   // namespace f4m_1421d8210

// @f4 0x1421d8230
namespace f4m_1421d8230 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1421d8230()
{
    return false;
}
}   // namespace f4m_1421d8230

// @f4 0x1421d8240
namespace f4m_1421d8240 {
extern float DAT_142c48d60;
extern uint64_t DAT_142ec9928;
extern uint64_t DAT_142ec9950;
extern uint64_t DAT_142ec9760;

struct ShapeData_1421d8240 {
    virtual uint32_t unk00();
    virtual uint32_t unk08();
    virtual uint32_t unk10();
    virtual uint32_t unk18();
    virtual uint32_t unk20();
    virtual uint32_t unk28();
    virtual uint32_t readPos(void* matrix);
};

struct Provider_1421d8240 {
    uint8_t unk00[0x58];                       
    ShapeData_1421d8240* shapeData;            
    void* morphData;                           
    bool HitTestShape(void* matrix, float x, float y, float morphRatio, void* gen, const void* tol, void* s9g) const;
};

struct ShapePosInfo_1421d8240 {
    uint32_t value;                            
    uint32_t unk04;                            
    uint32_t unk08;                            
    uint32_t unk0c;                            
    uint32_t unk10;                            
    uint32_t unk14;                            
    uint32_t unk18;                            
    uint32_t unk1c;                            
    uint32_t unk20;                            
    uint32_t unk24;                            
    uint32_t unk28;                            
    uint32_t unk2c;                            
};

struct Transformer_1421d8240 {
    virtual uint32_t unk00();
    virtual uint32_t unk08();
    virtual uint32_t unk10();
    virtual uint32_t hasStrokes();
    virtual uint32_t unk20();
    virtual uint32_t unk28();
    virtual void unk30();
    virtual void generateStrokes();
    uint8_t unk08_data[8];                     
    void* firstRef;                            
    void* secondRef;                           
};

struct MorphHolder_1421d8240 {
    float tolerance;                           
    uint8_t flag;                              
    uint8_t unk05[0x0b];                       
    uint8_t transformerStorage[0x20];          
    uint8_t scale9Storage[0x80];               
};

struct ShapeProxy_1421d8240 {
    uint64_t tag;                              
    void* data;                                
};

void FUN_1421d51b0(Transformer_1421d8240* transformer, ShapeData_1421d8240* shape,
                   void* morph, float morphRatio, const ShapePosInfo_1421d8240* pos);
bool FUN_1421d3bd0(Transformer_1421d8240* transformer, ShapeProxy_1421d8240* proxy,
                   float x, float y);
bool FUN_1421d4650(Transformer_1421d8240* transformer, ShapeProxy_1421d8240* proxy,
                   float x, float y, void* gen, const void* tol);
bool FUN_1421d36e0(Transformer_1421d8240* transformer, void* matrix, float x, float y);
void FUN_14210ec90(void* object);
void FUN_14210ead0(void* object);

// src: PC_PDB_2019 0x1421d8240
// Scaleform::Render::ShapeMeshProvider::HitTestShape (class modeled as Provider_1421d8240)
bool Provider_1421d8240::HitTestShape(void* matrix, float x, float y,
                   float morphRatio, void* gen, const void* tol, void* s9g) const
{
    Provider_1421d8240* self = const_cast<Provider_1421d8240*>(this);
    uint32_t position = self->shapeData->readPos(matrix);

    MorphHolder_1421d8240 holder;
    holder.tolerance = DAT_142c48d60;
    Transformer_1421d8240* transformer =
        reinterpret_cast<Transformer_1421d8240*>(holder.transformerStorage);

    ShapePosInfo_1421d8240 pos;
    pos.value = position;
    pos.unk04 = 0;
    pos.unk08 = 0;
    pos.unk0c = 0;
    pos.unk10 = 0;
    pos.unk14 = 0;
    pos.unk18 = 0;
    pos.unk1c = 0;
    pos.unk20 = 0;
    pos.unk24 = 0;
    pos.unk28 = 0;
    pos.unk2c = 0;
    holder.flag = 0;

    FUN_1421d51b0(transformer, self->shapeData, self->morphData, morphRatio, &pos);

    ShapeProxy_1421d8240 regular = { (uint64_t)&DAT_142ec9928, 0 };
    ShapeProxy_1421d8240 morphed = { (uint64_t)&DAT_142ec9950, 0 };
    ShapeProxy_1421d8240* chosen;
    if (s9g) {
        morphed.data = s9g;
        chosen = &morphed;
    } else {
        regular.data = matrix;
        chosen = &regular;
    }

    bool result;
    if (gen) {
        if (FUN_1421d3bd0(transformer, chosen, x, y))
            result = true;
        else if (transformer->hasStrokes()) {
            transformer->generateStrokes();
            result = FUN_1421d4650(transformer, chosen, x, y, gen, tol);
        } else {
            result = false;
        }
    } else {
        result = FUN_1421d36e0(transformer, matrix, x, y);
    }

    morphed.tag = (uint64_t)&DAT_142ec9760;
    regular.tag = (uint64_t)&DAT_142ec9760;
    if (transformer->secondRef)
        FUN_14210ec90(transformer->secondRef);
    if (transformer->firstRef)
        FUN_14210ec90(transformer->firstRef);
    FUN_14210ead0(transformer);
    return result;
}
}   // namespace f4m_1421d8240

// @f4 0x1421d83f0
namespace f4m_1421d83f0 {
namespace Scaleform { namespace Render
{
    template<typename T>
    class Matrix2x4
    {
    public:
        T M[2][4];
    };

    typedef Matrix2x4<float> Matrix2F;

    struct StrokeGenerator;
    struct ToleranceParams;
    struct Scale9GridInfo;

    class MeshProvider
    {
    public:
        virtual ~MeshProvider();

        volatile int RefCount;
    };

    class ShapeHitTester
    {
    public:
        virtual bool HitTestShape(const Matrix2F& m, float x, float y, float morphRatio,
                                  StrokeGenerator* gen, const ToleranceParams* tol) const = 0;
    };

    class MeshProvider_KeySupport : public MeshProvider, public ShapeHitTester
    {
    public:
        uint64_t unk18;
        uint64_t unk20;
    };

    class ShapeMeshProvider : public MeshProvider_KeySupport
    {
    public:
        virtual bool HitTestShape(const Matrix2F& m, float x, float y, float morphRatio,
                                  StrokeGenerator* gen, const ToleranceParams* tol) const;

        bool HitTestShape(const Matrix2F& m, float x, float y, float morphRatio,
                          StrokeGenerator* gen, const ToleranceParams* tol, Scale9GridInfo* s9g) const;
    };

    // The hit test without a scale-9 grid.
    // src: PC_PDB_2019 0x1421d83f0
    bool ShapeMeshProvider::HitTestShape(const Matrix2F& m, float x, float y, float morphRatio,
                                         StrokeGenerator* gen, const ToleranceParams* tol) const
    {
        return HitTestShape(m, x, y, morphRatio, gen, tol, 0);
    }
} }
}   // namespace f4m_1421d83f0

// @f4 0x1421d8430
namespace f4m_1421d8430 {
namespace Scaleform {
namespace Render {

template <class T>
struct Matrix2x4Data
{
    T M[2][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T>
{
public:
    bool IsFreeRotation(T epsilon) const;
};

template <class T>
struct Point
{
    T x, y;
};

template <class T>
inline T Abs(T v) { return (T)fabs(v); }

// src: PC_PDB_2019 0x1421d8430
template <>
bool Matrix2x4<float>::IsFreeRotation(float epsilon) const
{
    Point<float> p;
    p.x = M[0][1] * 0.0f + M[0][0] + 0.0f;
    p.y = M[1][1] * 0.0f + M[1][0] + 0.0f;
    return Abs(p.x) > epsilon && Abs(p.y) > epsilon;
}
}
}
}   // namespace f4m_1421d8430

// @f4 0x1421d8490
namespace f4m_1421d8490 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1421d8490()
{
    return true;
}
}   // namespace f4m_1421d8490

// @f4 0x1421d84a0
namespace f4m_1421d84a0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1421d84a0()
{
    return true;
}
}   // namespace f4m_1421d84a0

// @f4 0x1421d84b0
namespace f4m_1421d84b0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1421d84b0()
{
    return true;
}
}   // namespace f4m_1421d84b0

// @f4 0x1421d84c0
namespace f4m_1421d84c0 {
struct ArrayData
{
    uint8_t* data;
    uint64_t size;
    uint64_t capacity;
};

struct Encoder
{
    ArrayData* data;
};

struct ShapeData
{
    uint8_t pad0[0x10];
    uint32_t status;
    uint8_t pad14[0x34];
    ArrayData* Data;
    uint32_t StartingPos;
    float StartX;
    float StartY;
    float LastX;
    float LastY;
};

extern "C" void FUN_1421d9890(ArrayData*, ArrayData*, uint64_t);
extern "C" void FUN_1421da630(Encoder*, float);

void FUN_1421d84c0(ShapeData* shape, float x, float y)
{
    ArrayData* data = shape->Data;
    ArrayData* __restrict rdata = data;
    Encoder encoder;
    (&encoder.data)[0] = rdata;
    uint64_t oldSize = rdata->size;
    uint64_t newSize = oldSize + 1;
    if (newSize < oldSize)
    {
        uint64_t cap = rdata->capacity >> 1;
        if (newSize >= cap)
        {
            goto reserveDone;
        }
        FUN_1421d9890(rdata, rdata, newSize);
    }
    else
    {
        if (newSize <= rdata->capacity)
        {
            goto reserveDone;
        }
        uint64_t grown = newSize >> 2;
        grown += newSize;
        FUN_1421d9890(rdata, rdata, grown);
    }
reserveDone:
    uint8_t* bytes = data->data;
    (&data->size)[0] = newSize;
    bytes[newSize - 1] = 3;
    FUN_1421da630(&encoder, x);
    FUN_1421da630(&encoder, y);
    shape->status = 4;
    shape->LastX = x;
    shape->LastY = y;
}
}   // namespace f4m_1421d84c0

// @f4 0x1421d8580
namespace f4m_1421d8580 {
struct LogInfo
{
    uint32_t unknown000;
};

struct Logger
{
    virtual void unknown000();
    virtual void unknown008(LogInfo* info, const char* format, va_list args);
};

void FUN_1421d8580(Logger* object, const char* format, ...)
{
    LogInfo info;
    info.unknown000 = 0x21000;
    va_list args;
    va_start(args, format);
    object->unknown008(&info, format, args);
}
}   // namespace f4m_1421d8580

// @f4 0x1421d85c0
namespace f4m_1421d85c0 {
// src: PC_PDB_2019 0x1421d85c0 (function name)
// src: PDB 1.10.155 (class, struct and member names and layouts of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct, member Capacity)
    struct ArrayDefaultPolicy
    {
        size_t GetCapacity() const { return Capacity; }

        size_t Capacity;
    };

    // src: PDB 1.10.155 (struct template, allocator of plain-data elements)
    template <class T, int StatTag>
    struct AllocatorLH_POD
    {
        static void Construct(T* dest, const T& source) { *dest = source; }
    };

    // src: PDB 1.10.155 (struct template, members Data, Size, Policy; Reserve is a kept out-of-line copy)
    template <class T, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, size_t newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, size_t newSize)
        {
            size_t oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                    Reserve(pheapAddr, newSize);
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T* Data;
        size_t Size;
        PolicyT Policy;
    };

    // src: PDB 1.10.155 (struct template, PushBack)
    template <class T, class AllocT, class PolicyT>
    struct ArrayData : ArrayDataBase<T, AllocT, PolicyT>
    {
        typedef T ValueType;

        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            AllocT::Construct(this->Data + this->Size - 1, val);
        }
    };

    // src: PDB 1.10.155 (class template, member Data, PushBack)
    template <class ArrayDataT>
    class ArrayBase
    {
    public:
        void PushBack(const typename ArrayDataT::ValueType& val) { Data.PushBack(val); }

        ArrayDataT Data;
    };

    // src: PDB 1.10.155 (class template, array of plain-data elements in the local heap)
    template <class T, int StatTag, class PolicyT>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, StatTag>, PolicyT> >
    {
    };

    namespace Render
    {
        // src: PDB 1.10.155 (class template, member Data; WriteFloat is a kept out-of-line copy)
        template <class ContT>
        class PathDataEncoder
        {
        public:
            PathDataEncoder(ContT& data) : Data(&data) {}

            void WriteChar(char v) { Data->PushBack(unsigned char(v)); }
            void WriteFloat(float v)
            {
                const unsigned char* p = (const unsigned char*)&v;
                Data->PushBack(p[0]);
                Data->PushBack(p[1]);
                Data->PushBack(p[2]);
                Data->PushBack(p[3]);
            }

        private:
            ContT* Data;
        };

        // src: PDB 1.10.155 (class template, members Status, Data, StartX, StartY, LastX, LastY; gaps named by offset)
        template <class ContT>
        class ShapeDataFloatTempl
        {
            enum DataStatus
            {
                Status_MoveTo = 3
            };

            enum DataTags
            {
                Tag_MoveTo = 2
            };

        public:
            void MoveTo(float x, float y);

            unsigned char unknown000[0x10];
            DataStatus Status;
            unsigned char unknown014[0x34];
            ContT* Data;
            unsigned char unknown050[4];
            float StartX, StartY;
            float LastX, LastY;
        };

        template <>
        void ShapeDataFloatTempl<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >::MoveTo(float x, float y)
        {
            PathDataEncoder<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> > encoder(*Data);
            encoder.WriteChar(Tag_MoveTo);
            encoder.WriteFloat(x);
            encoder.WriteFloat(y);
            Status = Status_MoveTo;
            StartX = x; StartY = y;
            LastX = x; LastY = y;
        }
    }
}
}   // namespace f4m_1421d85c0

// @f4 0x1421d8680
namespace f4m_1421d8680 {
// Empty stub: returns immediately without touching any state.
void FUN_1421d8680() {
}
}   // namespace f4m_1421d8680

// @f4 0x1421d8690
namespace f4m_1421d8690 {
// Empty stub: returns immediately without touching any state.
void FUN_1421d8690() {
}
}   // namespace f4m_1421d8690

// @f4 0x1421d86a0
namespace f4m_1421d86a0 {
namespace Scaleform
{
    namespace Render
    {
        namespace Math2D
        {
            void PointOnCubicCurve(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4, float t, float* x, float* y);
        }
    }
}

// The point at parameter t on the cubic curve (de Casteljau).
// src: PC_PDB_2019 0x1421d86a0
void Scaleform::Render::Math2D::PointOnCubicCurve(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4, float t, float* x, float* y)
{
    float x12 = x1 + t * (x2 - x1);
    float y12 = y1 + t * (y2 - y1);
    float x23 = x2 + t * (x3 - x2);
    float y23 = y2 + t * (y3 - y2);
    float x34 = x3 + t * (x4 - x3);
    float y34 = y3 + t * (y4 - y3);
    float x123 = x12 + t * (x23 - x12);
    float y123 = y12 + t * (y23 - y12);
    float x234 = x23 + t * (x34 - x23);
    float y234 = y23 + t * (y34 - y23);
    *x = x123 + t * (x234 - x123);
    *y = y123 + t * (y234 - y123);
}
}   // namespace f4m_1421d86a0

// @f4 0x1421d87d0
namespace f4m_1421d87d0 {
namespace Scaleform { namespace Render { namespace Math2D {
    void PointOnQuadCurve(float, float, float, float, float, float, float, float*, float*);
}}}

// src: PC_PDB_2019 0x1421d87d0 (function name)
// src: PDB 1.10.155 (parameter names)
void Scaleform::Render::Math2D::PointOnQuadCurve(float x1, float y1, float x2, float y2, float x3, float y3, float t, float* x, float* y)
{
    float amount;
    float scale;

    amount = (x2 - x1) * t + x1;
    scale = (y2 - y1) * t + y1;
    *x = ((x3 - x2) * t + x2 - amount) * t + amount;
    *y = ((y3 - y2) * t + y2 - scale) * t + scale;
}
}   // namespace f4m_1421d87d0

// @f4 0x1421d8860
namespace f4m_1421d8860 {
namespace Scaleform {
typedef unsigned __int64 UPInt;
struct ArrayDefaultPolicy {
    UPInt GetCapacity() const { return Capacity; }
    UPInt Capacity;
};
template <class T, int SID>
struct AllocatorLH_POD {
    static void Construct(void* p, const T& source) { *static_cast<T*>(p) = source; }
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    typedef T ValueType;
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize) {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val) {
        this->ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};
template <class ArrayDataT>
class ArrayBase {
public:
    typedef typename ArrayDataT::ValueType ValueType;
    void PushBack(const ValueType& val);
    ArrayDataT Data;
};
}

using namespace Scaleform;
typedef ArrayData<unsigned char, AllocatorLH_POD<unsigned char, 2>, ArrayDefaultPolicy> UByteData;

// src: PC_PDB_2019 0x1421d8860
template <>
void ArrayBase<UByteData>::PushBack(const unsigned char& val) {
    Data.PushBack(val);
}
}   // namespace f4m_1421d8860

// @f4 0x1421d88d0
namespace f4m_1421d88d0 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void DestructArray(T*, UPInt) {}
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val);

    ArrayData Data;
};
}



namespace Scaleform {
// src: PC_PDB_2019 0x1421d88d0
template <>
void ArrayBase<ArrayData<unsigned int, AllocatorLH_POD<unsigned int, 2>, ArrayDefaultPolicy> >::PushBack(unsigned int const& val)
{
    Data.PushBack(val);
}
}
}   // namespace f4m_1421d88d0

// @f4 0x1421d8950
namespace f4m_1421d8950 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;


    template<class T, int SID>
    struct AllocatorLH_POD
    {
        static void Construct(void* p, const T& source)
        {
            *static_cast<T*>(p) = source;
        }

        static void ConstructArray(void*, UPInt)
        {
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1421d8950
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<unsigned char, AllocatorLH_POD<unsigned char, 2>, ArrayDefaultPolicy>::PushBack(unsigned char const& val);
}
}   // namespace f4m_1421d8950

// @f4 0x1421d89c0
namespace f4m_1421d89c0 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;


    template<class T, int SID>
    struct AllocatorLH_POD
    {
        static void Construct(void* p, const T& source)
        {
            *static_cast<T*>(p) = source;
        }

        static void ConstructArray(void*, UPInt)
        {
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1421d89c0
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<unsigned int, AllocatorLH_POD<unsigned int, 2>, ArrayDefaultPolicy>::PushBack(unsigned int const& val);
}
}   // namespace f4m_1421d89c0

// @f4 0x1421d8a30
namespace f4m_1421d8a30 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void DestructArray(T*, UPInt) {}
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val);
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};
}

namespace Scaleform {
namespace Render {
class ShapeMeshProvider
{
public:
    enum I9gType : int;

    struct DrawLayerType
    {
        unsigned int StartPos;
        unsigned int StartFill;
        unsigned int FillCount;
        unsigned int StrokeStyle;
        Scaleform::Render::ShapeMeshProvider::I9gType Image9GridType;
    };
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421d8a30
template <>
void ArrayData<Scaleform::Render::ShapeMeshProvider::DrawLayerType, AllocatorLH_POD<Scaleform::Render::ShapeMeshProvider::DrawLayerType, 2>, ArrayDefaultPolicy>::PushBack(Scaleform::Render::ShapeMeshProvider::DrawLayerType const& val)
{
    BaseType::ResizeNoConstruct(this, this->Size + 1);
    AllocatorType::Construct(this->Data + this->Size - 1, val);
}
}
}   // namespace f4m_1421d8a30

// @f4 0x1421d8ac0
namespace f4m_1421d8ac0 {
struct MemoryHeap_1421d8ac0 {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_1421d8ac0*, size_t, const void*))vtbl[10])(this, sz, info);
    }
    __forceinline void* Realloc(void* p, size_t sz) {
        return ((void* (*)(MemoryHeap_1421d8ac0*, void*, size_t))vtbl[11])(this, p, sz);
    }
    __forceinline void* AllocAutoHeap(const void* thisPtr, size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_1421d8ac0*, const void*, size_t, const void*))vtbl[14])(this, thisPtr, sz, info);
    }
};

extern "C" extern MemoryHeap_1421d8ac0* DAT_146577eb0;


struct ArrayStaticBuffPOD_1421d8ac0 {
    MemoryHeap_1421d8ac0* pHeap;
    size_t Size;
    size_t Reserved;
    uint32_t StaticBuff[16];
    uint32_t* Data;

    void PushBack(const uint32_t& val);
};

// src: PC_PDB_2019 0x1421d8ac0
void ArrayStaticBuffPOD_1421d8ac0::PushBack(const uint32_t& val) {
    if (Size < 16) {
        StaticBuff[Size++] = val;
        return;
    }
    if (Size == 16) {
        Reserved *= 2;
        uint32_t* newData;
        if (pHeap) {
            newData = static_cast<uint32_t*>(pHeap->Alloc(Reserved * sizeof(uint32_t), 0));
        } else {
            newData = static_cast<uint32_t*>(DAT_146577eb0->AllocAutoHeap(this, Reserved * sizeof(uint32_t), 0));
        }
        Data = newData;
        memcpy(newData, StaticBuff, sizeof(StaticBuff));
    } else if (Size >= Reserved) {
        Reserved *= 2;
        Data = static_cast<uint32_t*>(DAT_146577eb0->Realloc(Data, Reserved * sizeof(uint32_t)));
    }
    Data[Size++] = val;
}
}   // namespace f4m_1421d8ac0

// @f4 0x1421d8bf0
namespace f4m_1421d8bf0 {
struct MemoryHeap_1421d8bf0 {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_1421d8bf0*, size_t, const void*))vtbl[10])(this, sz, info);
    }
    __forceinline void* Realloc(void* p, size_t sz) {
        return ((void* (*)(MemoryHeap_1421d8bf0*, void*, size_t))vtbl[11])(this, p, sz);
    }
    __forceinline void* AllocAutoHeap(const void* thisPtr, size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_1421d8bf0*, const void*, size_t, const void*))vtbl[14])(this, thisPtr, sz, info);
    }
};

extern "C" extern MemoryHeap_1421d8bf0* DAT_146577eb0;

struct Elem_1421d8bf0 { uint64_t a, b, c, d; };

struct ArrayStaticBuffPOD_1421d8bf0 {
    MemoryHeap_1421d8bf0* pHeap;
    size_t Size;
    size_t Reserved;
    Elem_1421d8bf0 StaticBuff[16];
    Elem_1421d8bf0* Data;

    void PushBack(const Elem_1421d8bf0& val);
};

// src: PC_PDB_2019 0x1421d8bf0
void ArrayStaticBuffPOD_1421d8bf0::PushBack(const Elem_1421d8bf0& val) {
    if (Size < 16) {
        StaticBuff[Size++] = val;
        return;
    }
    if (Size == 16) {
        Reserved *= 2;
        Elem_1421d8bf0* newData;
        if (pHeap) {
            newData = static_cast<Elem_1421d8bf0*>(pHeap->Alloc(Reserved * sizeof(Elem_1421d8bf0), 0));
        } else {
            newData = static_cast<Elem_1421d8bf0*>(DAT_146577eb0->AllocAutoHeap(this, Reserved * sizeof(Elem_1421d8bf0), 0));
        }
        Data = newData;
        memcpy(newData, StaticBuff, sizeof(StaticBuff));
    } else if (Size >= Reserved) {
        Reserved *= 2;
        Data = static_cast<Elem_1421d8bf0*>(DAT_146577eb0->Realloc(Data, Reserved * sizeof(Elem_1421d8bf0)));
    }
    Data[Size++] = val;
}
}   // namespace f4m_1421d8bf0

// @f4 0x1421d8d70
namespace f4m_1421d8d70 {
struct MemoryHeap_1421d8d70 {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_1421d8d70*, size_t, const void*))vtbl[10])(this, sz, info);
    }
    __forceinline void* Realloc(void* p, size_t sz) {
        return ((void* (*)(MemoryHeap_1421d8d70*, void*, size_t))vtbl[11])(this, p, sz);
    }
    __forceinline void* AllocAutoHeap(const void* thisPtr, size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_1421d8d70*, const void*, size_t, const void*))vtbl[14])(this, thisPtr, sz, info);
    }
};

extern "C" extern MemoryHeap_1421d8d70* DAT_146577eb0;

struct Elem_1421d8d70 { uint32_t a, b, c, d, e, f; };

typedef Elem_1421d8d70 ElemT_1421d8d70;
struct ArrayStaticBuffPOD_1421d8d70 {
    MemoryHeap_1421d8d70* pHeap;
    size_t Size;
    size_t Reserved;
    ElemT_1421d8d70 StaticBuff[32];
    ElemT_1421d8d70* Data;

    void PushBack(const ElemT_1421d8d70& val);
};

// src: PC_PDB_2019 0x1421d8d70
void ArrayStaticBuffPOD_1421d8d70::PushBack(const ElemT_1421d8d70& val) {
    if (Size < 32) {
        StaticBuff[Size++] = val;
        return;
    }
    if (Size == 32) {
        Reserved *= 2;
        ElemT_1421d8d70* newData;
        if (pHeap) {
            newData = static_cast<ElemT_1421d8d70*>(pHeap->Alloc(Reserved * sizeof(ElemT_1421d8d70), 0));
        } else {
            newData = static_cast<ElemT_1421d8d70*>(DAT_146577eb0->AllocAutoHeap(this, Reserved * sizeof(ElemT_1421d8d70), 0));
        }
        Data = newData;
        memcpy(newData, StaticBuff, sizeof(StaticBuff));
    } else if (Size >= Reserved) {
        Reserved *= 2;
        Data = static_cast<ElemT_1421d8d70*>(DAT_146577eb0->Realloc(Data, Reserved * sizeof(ElemT_1421d8d70)));
    }
    Data[Size++] = val;
}
}   // namespace f4m_1421d8d70

// @f4 0x1421d8f50
namespace f4m_1421d8f50 {
// src: PC_PDB_2019 0x1421d8f50 (function name)
// src: PDB 1.10.155 (class, struct and member names and layouts of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct, member Capacity)
    struct ArrayDefaultPolicy
    {
        size_t GetCapacity() const { return Capacity; }

        size_t Capacity;
    };

    // src: PDB 1.10.155 (struct template, allocator of plain-data elements)
    template <class T, int StatTag>
    struct AllocatorLH_POD
    {
        static void Construct(T* dest, const T& source) { *dest = source; }
    };

    // src: PDB 1.10.155 (struct template, members Data, Size, Policy; Reserve is a kept out-of-line copy)
    template <class T, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, size_t newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, size_t newSize)
        {
            size_t oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                    Reserve(pheapAddr, newSize);
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T* Data;
        size_t Size;
        PolicyT Policy;
    };

    // src: PDB 1.10.155 (struct template, PushBack)
    template <class T, class AllocT, class PolicyT>
    struct ArrayData : ArrayDataBase<T, AllocT, PolicyT>
    {
        typedef T ValueType;

        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            AllocT::Construct(this->Data + this->Size - 1, val);
        }
    };

    // src: PDB 1.10.155 (class template, member Data, PushBack)
    template <class ArrayDataT>
    class ArrayBase
    {
    public:
        void PushBack(const typename ArrayDataT::ValueType& val) { Data.PushBack(val); }

        ArrayDataT Data;
    };

    // src: PDB 1.10.155 (class template, array of plain-data elements in the local heap)
    template <class T, int StatTag, class PolicyT>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, StatTag>, PolicyT> >
    {
    };

    namespace Render
    {
        // src: PDB 1.10.155 (class template, member Data; WriteFloat is a kept out-of-line copy)
        template <class ContT>
        class PathDataEncoder
        {
        public:
            PathDataEncoder(ContT& data) : Data(&data) {}

            void WriteChar(char v) { Data->PushBack(unsigned char(v)); }
            void WriteFloat(float v)
            {
                const unsigned char* p = (const unsigned char*)&v;
                Data->PushBack(p[0]);
                Data->PushBack(p[1]);
                Data->PushBack(p[2]);
                Data->PushBack(p[3]);
            }

        private:
            ContT* Data;
        };

        // src: PDB 1.10.155 (class template, members Status, Data, StartX, StartY, LastX, LastY; gaps named by offset)
        template <class ContT>
        class ShapeDataFloatTempl
        {
            enum DataStatus
            {
                Status_EdgeTo = 4
            };

            enum DataTags
            {
                Tag_QuadTo = 4
            };

        public:
            void QuadTo(float cx, float cy, float ax, float ay);

            unsigned char unknown000[0x10];
            DataStatus Status;
            unsigned char unknown014[0x34];
            ContT* Data;
            unsigned char unknown050[4];
            float StartX, StartY;
            float LastX, LastY;
        };

        template <>
        void ShapeDataFloatTempl<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >::QuadTo(float cx, float cy, float ax, float ay)
        {
            PathDataEncoder<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> > encoder(*Data);
            encoder.WriteChar(Tag_QuadTo);
            encoder.WriteFloat(cx);
            encoder.WriteFloat(cy);
            encoder.WriteFloat(ax);
            encoder.WriteFloat(ay);
            Status = Status_EdgeTo;
            LastX = ax; LastY = ay;
        }
    }
}
}   // namespace f4m_1421d8f50
