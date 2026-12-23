// src/f4staging/f4blk_140680000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14068dee0
namespace f4m_14068dee0 {
uint64_t FUN_141b97a60(uint64_t, uint64_t);

extern unsigned char DAT_145a01298[];

void FUN_14068dee0(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        const uint64_t value141 = *reinterpret_cast<const uint64_t*>(arg1 + 0x138);
        if (!(value141 == 0)) {
            const uint8_t value261 = *reinterpret_cast<const uint8_t*>(value141 + 0x30);
            if (!((value261 & 2) <= 0)) {
                FUN_141b97a60(arg1, reinterpret_cast<uintptr_t>(DAT_145a01298));
                *reinterpret_cast<uint32_t*>(value141 + 0x2c) = 0x7fffffff;
            }
        }
    }
}
}   // namespace f4m_14068dee0

// @f4 0x14068df30
namespace f4m_14068df30 {
struct FUN_14068df30_Data
{
    uint8_t  unk00[0x2c];
    int32_t  unk2C; // 0x2c
    uint32_t flags; // 0x30
};

struct FUN_14068df30_Node
{
    void FUN_141b97a60(void* value);

    uint8_t             unk000[0x138];
    FUN_14068df30_Data* data; // 0x138
};

extern uint8_t DAT_145a01298[];

// The four nodes a lookup fills in.
struct FUN_14068df30_Nodes
{
    FUN_14068df30_Node** first;
    FUN_14068df30_Node** second;
    FUN_14068df30_Node** third;
    FUN_14068df30_Node** fourth;
};

struct FUN_14068df30_Graph
{
    void FUN_140692570(FUN_14068df30_Nodes* nodes);
};

inline void FUN_14068df30_Reset(FUN_14068df30_Node* node)
{
    if (node)
    {
        FUN_14068df30_Data* data = node->data;
        if (data && (data->flags & 2u) > 0)
        {
            node->FUN_141b97a60(DAT_145a01298);
            data->unk2C = 0x7fffffff;
        }
    }
}

// Reasoned: the owner's scene graph, reached through virtual 0x408.
class FUN_14068df30_Owner
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();
    virtual void Unk03E();
    virtual void Unk03F();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void Unk04E();
    virtual void Unk04F();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05A();
    virtual void Unk05B();
    virtual void Unk05C();
    virtual void Unk05D();
    virtual void Unk05E();
    virtual void Unk05F();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk06A();
    virtual void Unk06B();
    virtual void Unk06C();
    virtual void Unk06D();
    virtual void Unk06E();
    virtual void Unk06F();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk07A();
    virtual void Unk07B();
    virtual void Unk07C();
    virtual void Unk07D();
    virtual void Unk07E();
    virtual void Unk07F();
    virtual void Unk080();
    virtual FUN_14068df30_Graph* GetGraph(); // 0x408

    void FUN_14068df30();
};

// Finds the four nodes and resets the timer of the first two when their data is flagged.
void FUN_14068df30_Owner::FUN_14068df30()
{
    FUN_14068df30_Node* c = NULL;
    FUN_14068df30_Node* a = NULL;
    FUN_14068df30_Node* b = NULL;
    FUN_14068df30_Node* d = NULL;
    FUN_14068df30_Graph* graph = GetGraph();
    FUN_14068df30_Nodes nodes = { &c, &b, &a, &d };
    graph->FUN_140692570(&nodes);
    FUN_14068df30_Reset(a);
    FUN_14068df30_Reset(b);
}
}   // namespace f4m_14068df30
