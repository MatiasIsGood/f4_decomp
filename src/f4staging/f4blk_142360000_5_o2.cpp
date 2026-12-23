// src/f4staging/f4blk_142360000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <math.h>

// @f4 0x1423656a0
namespace f4m_1423656a0 {
namespace Scaleform { namespace Render {

class BundleEntry;
class CacheEffect;

class BundleEntryRange
{
public:
    BundleEntryRange() : pFirst(0), pLast(0), Length(0) {}

    BundleEntry* pFirst;
    BundleEntry* pLast;
    uint32_t Length;
};

class TreeCacheNode;

class CacheEffectChain
{
    friend class TreeCacheNode;
    void updateBundleChain(CacheEffect* effect, BundleEntryRange* contentChain, BundleEntryRange* maskChain);

public:
    CacheEffect* pFirst;
};

class TreeCacheNode
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void updateMaskPattern(BundleEntryRange* range, void* unused);   // 0x50

    void updateEffectChain(BundleEntryRange* contentChain);

    char pad08[0x38 - 0x08];
    CacheEffectChain Effects;   // 0x38
    TreeCacheNode* pMask;       // 0x40
};

// src: PC_PDB_2019 0x1423656a0
void TreeCacheNode::updateEffectChain(BundleEntryRange* contentChain)
{
    if (pMask)
    {
        BundleEntryRange maskPattern;
        pMask->updateMaskPattern(&maskPattern, 0);
        if (Effects.pFirst)
            Effects.updateBundleChain(Effects.pFirst, contentChain, &maskPattern);
    }
    else
    {
        if (Effects.pFirst)
            Effects.updateBundleChain(Effects.pFirst, contentChain, 0);
    }
}

}}
}   // namespace f4m_1423656a0

// @f4 0x1423658c0
namespace f4m_1423658c0 {
// src: PC_PDB_2019 0x1423658c0
// Scaleform::Render::TreeCacheNode::updateMaskCache

namespace Scaleform {
namespace Render {

class TreeNode;
class TreeCacheNode;

enum StateType
{
    State_MaskNode = 4
};

class State
{
public:
    const void* pInterface;
    void* pData;
};

class StateBag
{
public:
    const State* GetState(StateType type) const;

    void* pData;
    uint64_t count;
};

struct EntryTable
{
    uint8_t header[0x28];
    uintptr_t entries[1];
};

class TreeNode
{
public:
    class NodeData
    {
    public:
        virtual ~NodeData();
        virtual void Unused08();
        virtual void Unused10();
        virtual void Unused18();
        virtual void Unused20();
        virtual void Unused28();
        virtual void updateCache(TreeCacheNode* parent, TreeCacheNode* insert, TreeNode* node, uint16_t depth) const;

        uint16_t type;
        uint16_t flags;
        uint32_t padding0C;
        float matrix[12];
        StateBag states;

        bool HasMask() const { return (static_cast<uint8_t>(flags >> 4) & 1) != 0; }
    };

    struct EntryPage
    {
        uint8_t header[0x28];
        EntryTable* table;
        uint64_t reserved30;
        TreeNode* firstEntry;
    };

    const NodeData* GetDisplayData() const
    {
        const EntryPage* page = reinterpret_cast<const EntryPage*>(reinterpret_cast<uintptr_t>(this) & ~static_cast<uintptr_t>(0xfff));
        const TreeNode* entries = reinterpret_cast<const TreeNode*>(&page->firstEntry);
        const unsigned index = static_cast<unsigned>(this - entries);
        return reinterpret_cast<const NodeData*>(page->table->entries[index] & ~static_cast<uintptr_t>(1));
    }

    void* pNative;
    void* pParentNode;
    void* pNextNode;
    TreeCacheNode* pRenderCache;
    uint64_t reserved20;
    uint64_t reserved28;
    uint64_t reserved30;
};

class TreeCacheRoot;

class TreeCacheNode
{
public:
    virtual ~TreeCacheNode();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual void Unused20();
    virtual void Unused28();
    virtual void Unused30();
    virtual void Unused38();
    virtual void Unused40();
    virtual void Unused48();
    virtual void Unused50();
    virtual bool IsPatternChainValid() const;

    void RemoveFromParent();
    void updateMaskCache(const TreeNode::NodeData* data, uint16_t depth, bool updateSubtree);

    TreeCacheNode* pPrev;
    TreeCacheNode* pNext;
    TreeCacheRoot* pRoot;
    TreeNode* pNode;
    void* pRenderer2D;
    TreeCacheNode* pParent;
    void* Effects;
    TreeCacheNode* pMask;
    uint16_t Depth;
    uint16_t Flags;
    uint32_t UpdateFlags;
    TreeCacheNode* pNextUpdate;
};

class TreeCacheRoot
{
public:
    void AddToUpdate(TreeCacheNode* node, uint32_t changeBits)
    {
        if (!(node->UpdateFlags & 0x80000000))
        {
            node->pNextUpdate = pUpdateList;
            pUpdateList = node;
            changeBits |= 0x80000000;
        }
        node->UpdateFlags |= changeBits;
    }

    uint8_t nodeState[0xb8];
    TreeCacheNode* pUpdateList;
};

} // namespace Render
} // namespace Scaleform

extern Scaleform::Render::TreeCacheNode* DAT_146591b88;
extern const Scaleform::Render::TreeNode::NodeData* DAT_146591b90;
extern Scaleform::Render::TreeNode* DAT_146591b98;

namespace Scaleform {
namespace Render {

void TreeCacheNode::updateMaskCache(const TreeNode::NodeData* data, uint16_t depth, bool updateSubtree)
{
    DAT_146591b88 = this;
    DAT_146591b90 = data;
    if (data->HasMask())
    {
        const State* maskState = data->states.GetState(State_MaskNode);
        TreeNode* maskNode = static_cast<TreeNode*>(maskState->pData);
        DAT_146591b98 = maskNode;
        if (updateSubtree)
        {
            maskNode->GetDisplayData()->updateCache(this, 0, maskNode, depth);
            return;
        }
        if (maskNode->pRenderCache == pMask && pMask)
            return;
        maskNode->GetDisplayData()->updateCache(this, 0, maskNode, depth);
    }
    else
    {
        if (!pMask)
            return;
        pMask->RemoveFromParent();
    }
    if (pRoot && IsPatternChainValid())
        pRoot->AddToUpdate(this, 0x1000000);
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1423658c0

// @f4 0x142365a40
namespace f4m_142365a40 {
struct Matrix2F {
    float m[2][4];

    void FUN_14204f140(const Matrix2F& other);
};

struct Matrix3F {
    float m[3][4];

    void FUN_142104bf0(const Matrix3F& other);
};

struct NodeData {
    uint64_t unk00;
    uint64_t unk08;
    union {
        Matrix2F m2;
        Matrix3F m3;
    };  // +0x10
};

struct NodeDataTable {
    uint8_t unk00[0x28];
    uintptr_t data[1];  // +0x28, tagged NodeData pointers
};

struct PageEntry {
    uint8_t unk00[0x38];
};

// Entries live in 4 KB pages; the page header points at the table holding each entry's data.
struct EntryPage {
    uint8_t unk00[0x28];
    NodeDataTable* table;  // +0x28
    uint64_t unk30;
    PageEntry entries[1];  // +0x38
};

struct RenderState {
    uint8_t unk00[0x10];
    Matrix3F matrix3D;  // +0x10
    uint8_t unk40[0x60];
    Matrix2F matrix2D;  // +0xa0
};

struct TreeNode {
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Draw(NodeData* data, RenderState* state, uint32_t flags);

    uint8_t unk08[0x18];
    PageEntry* entry;  // +0x20

    NodeData* GetData() const {
        EntryPage* page = reinterpret_cast<EntryPage*>(reinterpret_cast<uintptr_t>(entry) & ~static_cast<uintptr_t>(0xfff));
        uint32_t index = static_cast<uint32_t>(entry - page->entries);
        return reinterpret_cast<NodeData*>(page->table->data[index] & ~static_cast<uintptr_t>(1));
    }
};

struct NodeOwner {
    uint8_t unk00[0x40];
    TreeNode* node;  // +0x40

    void FUN_142365a40(RenderState* state, uint32_t flags);
};

void NodeOwner::FUN_142365a40(RenderState* state, uint32_t flags) {
    if (node) {
        NodeData* data = node->GetData();
        if ((flags & 0x80) == 0)
            state->matrix2D.FUN_14204f140(data->m2);
        else
            state->matrix3D.FUN_142104bf0(data->m3);
        node->Draw(data, state, flags);
    }
}
}   // namespace f4m_142365a40

// @f4 0x142365b10
namespace f4m_142365b10 {
extern double DAT_142c68000;

uint8_t * FUN_142365b10(uint8_t *argument1,uint8_t *argument2,uint8_t *argument3,float argument4)



{

  double value1;

  

  value1 = DAT_142c68000;

  argument1[2] = (char)(int64_t)

                     ((double)(((float)argument3[2] - (float)argument2[2]) * argument4 + (float)argument2[2]

                              ) + DAT_142c68000);

  argument1[1] = (char)(int64_t)

                     ((double)(((float)argument3[1] - (float)argument2[1]) * argument4 + (float)argument2[1]

                              ) + value1);

  *argument1 = (char)(int64_t)

                   ((double)(((float)*argument3 - (float)*argument2) * argument4 + (float)*argument2) +

                   value1);

  argument1[3] = (char)(int64_t)

                     ((double)(((float)argument3[3] - (float)argument2[3]) * argument4 + (float)argument2[3]

                              ) + value1);

  return argument1;

}
}   // namespace f4m_142365b10

// @f4 0x142365bf0
namespace f4m_142365bf0 {
void FUN_142365bf0(double hue, double saturation, double intensity, double &red,
                   double &green, double &blue) {
  double r, g, b;
  if (hue == 0.0) {
    r = g = b = intensity;
  } else if (hue > 0.0 && hue < 2.0943951023931957) {
    double slope = tan(hue - 1.0471975511965979) * (1.0 / sqrt(3.0));
    double upper = 1.5 * slope + 1.5;
    b = intensity * (1.0 - saturation);
    double lower = 1.5 * slope + 0.5;
    g = intensity * upper - b * lower;
    r = 3.0 * intensity - g - b;
  } else if (hue >= 2.0943951023931957 && hue < 4.188790204786391) {
    double slope = tan(hue - 3.141592653589793) * (1.0 / sqrt(3.0));
    double upper = 1.5 * slope + 1.5;
    r = intensity * (1.0 - saturation);
    double lower = 1.5 * slope + 0.5;
    b = intensity * upper - r * lower;
    g = 3.0 * intensity - b - r;
  } else {
    double slope = tan(hue - 5.235987755982989) * (1.0 / sqrt(3.0));
    double upper = 1.5 * slope + 1.5;
    g = intensity * (1.0 - saturation);
    double lower = 1.5 * slope + 0.5;
    r = intensity * upper - g * lower;
    b = 3.0 * intensity - r - g;
  }
  red = r;
  green = g;
  blue = b;
}
}   // namespace f4m_142365bf0

// @f4 0x142365e10
namespace f4m_142365e10 {
// src: PC_PDB_2019 0x142365e10 (function name, class name)
// src: PDB 1.10.155 (parameter names, layout)
namespace Scaleform
{
    namespace Alg
    {
        // the library declares its min helper forced inline
        template <typename T>
        __forceinline const T Min(const T a, const T b)
        {
            return (a < b) ? a : b;
        }
    }

    namespace Render
    {
        // src: PDB 1.10.155 (size 0x4; its union of channels and raw word is unused here, so an offset gap)
        class Color
        {
        public:
            static void ConvertRGBToHSI(double r, double g, double b, double* ph, double* ps, double* pi);

            uint8_t unknown000[0x4];
        };

        // intensity is the channels' mean, saturation how far the smallest channel falls below it, and the hue the
        // angle of the colour around the grey axis (zero for a grey)
        void Color::ConvertRGBToHSI(double r, double g, double b, double* ph, double* ps, double* pi)
        {
            double intensity = (r + g + b) / 3.0;
            double saturation = (intensity == 0.0) ? 1.0 : 1.0 - Alg::Min(Alg::Min(r, g), b) / intensity;
            double hue;

            if (r == g && g == b)
            {
                hue = 0.0;
            }
            else
            {
                double angle = acos(0.5 * (r - g + r - b) / sqrt((r - g) * (r - g) + (r - b) * (g - b)));
                // the library's constant here is 2/pi, used for the lower half
                hue = (g > b) ? angle : 0.63661977236758134308 - angle;
            }

            *ph = hue;
            *ps = saturation;
            *pi = intensity;
        }
    }
}
}   // namespace f4m_142365e10

// @f4 0x142365f40
namespace f4m_142365f40 {
struct Local20;
struct Local18;
struct Local10;
struct Arg1;
struct Arg2;
struct Arg3;

struct Local20
{
	float f0;
	char pad04[0x4];
};

struct Local18
{
	float f0;
	char pad04[0x4];
};

struct Local10
{
	float f0;
	char pad04[0x4];
};

struct Arg1
{
	unsigned int u0;
};

struct Arg2
{
	unsigned int u0;
};

struct Arg3
{
	unsigned int u0;
};

void FUN_142365fb0(unsigned __int64, void*, void*, void*);

void FUN_142365f40(unsigned __int64 auiArg0, Arg1* apArg1, Arg2* apArg2, Arg3* apArg3)
{
	Local10 kLocal10;
	Local18 kLocal18;
	Local20 kLocal20;
	FUN_142365fb0(auiArg0, &kLocal10, &kLocal18, &kLocal20);
	unsigned int v0 = (int)(kLocal10.f0 * 360.0f);
	float v1 = kLocal20.f0 * 255.0f;
	float v2 = kLocal18.f0 * 255.0f;
	apArg1->u0 = v0;
	apArg2->u0 = (int)v2;
	apArg3->u0 = (int)v1;
}
}   // namespace f4m_142365f40

// @f4 0x142365fb0
namespace f4m_142365fb0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Color.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142365fb0

namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform { namespace Alg {
template <typename T> inline const T Min(const T a, const T b)
    { return (a < b) ? a : b; }
}}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
        UByte   Blue;
        UByte   Green;
        UByte   Red;
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
    inline void            GetRGBFloat  (float *pr, float *pg, float *pb) const;
    inline UByte           GetRed  () const        { return Channels.Red;  }
    inline UByte           GetGreen() const        { return Channels.Green; }
    inline UByte           GetBlue () const        { return Channels.Blue; }
     void            GetHSI(float *ph, float *ps, float *pi) const;
     static void __stdcall    ConvertRGBToHSI(Double r, Double g, Double b,
                                                        Double *ph, Double *ps, Double *pi);
};
inline void        Color::GetRGBFloat(float *pr, float *pg, float *pb) const
{
    *pr = GetRed()==0   ? 0 : GetRed()   / float(255);
    *pg = GetGreen()==0 ? 0 : GetGreen() / float(255);
    *pb = GetBlue()==0  ? 0 : GetBlue()  / float(255);
}
}}
namespace Scaleform { namespace Render {
void    Color::GetHSI(float *ph, float *ps, float *pi) const
{
    float tR, tG, tB;
    GetRGBFloat(&tR, &tG, &tB);
    Double nh, ns, ni;
    ConvertRGBToHSI(tR, tG, tB, &nh, &ns, &ni);
    *ph = (float)nh;
    *ps = (float)ns;
    *pi = (float)ni;
}
// @f4-second-body 0x142365e10
void    Color::ConvertRGBToHSI(Double r, Double g, Double b,
                               Double *ph, Double *ps, Double *pi)
 {
    Double i = (r+g+b) / (Double)3.0;
    Double s = (Double) ((i == 0.0) ? 1.0 : 1.0 - (Alg::Min(Alg::Min(r,g),b) / i));
    Double h;
    if (r == g && g == b)
        h = 0.0;
    else
    {
        Double t = (Double)acos((0.5*(r-g+r-b)) / (Double)sqrt((r-g)*(r-g)+(r-b)*(g-b)));
        h = (g > b) ? t : (double(0.63661977236758134308)) - t;
    }
    *ph = h;
    *ps = s;
    *pi = i;
}
}}
}   // namespace f4m_142365fb0
