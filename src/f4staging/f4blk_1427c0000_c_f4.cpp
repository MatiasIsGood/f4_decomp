// src/f4staging/f4blk_1427c0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "MemoryManager.h"

// @f4 0x1427cc180
namespace f4m_1427cc180 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kLighting = 0x1c
};

extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext()
    {
        DAT_146a8c9c0 = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class NiCloningProcess;

class BSLightingShaderProperty : public NiObject
{
public:
    __declspec(nothrow) BSLightingShaderProperty();
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    void CopyMembers(BSLightingShaderProperty* clone, NiCloningProcess& arCloneData);

private:
    char shaderData[0xd8];
};

// src: PC_PDB_2019 0x1427cc180
NiObject* BSLightingShaderProperty::CreateClone(NiCloningProcess& arCloneData)
{
    AutoMemContext context(kLighting);
    BSLightingShaderProperty* clone = new BSLightingShaderProperty;
    CopyMembers(clone, arCloneData);
    return clone;
}
}   // namespace f4m_1427cc180

// @f4 0x1427cc9f0
namespace f4m_1427cc9f0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

struct BSFixedString
{
    ~BSFixedString();

    const char* data;
};

struct BSRenderPass;
void FUN_14287d350(BSRenderPass* pass);
void FUN_14287d600(BSRenderPass* pass, size_t size);

// Holds a list of render passes; its destructor is FUN_1427bba60.
struct RenderPassList_FUN_1427bba60
{
    ~RenderPassList_FUN_1427bba60();

    BSRenderPass* head;
};

// src: RTTI (BSShaderProperty is the base of BSLightingShaderProperty); its destructor is FUN_1427bb9d0.
class BSShaderProperty_FUN_1427bb9d0
{
public:
    virtual ~BSShaderProperty_FUN_1427bb9d0();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t flags;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
};

// src: RTTI
class BSLightingShaderProperty : public BSShaderProperty_FUN_1427bb9d0
{
public:
    virtual ~BSLightingShaderProperty();

    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    RenderPassList_FUN_1427bba60 passLists[3];
    BSRenderPass* depthPass;
    RenderPassList_FUN_1427bba60 passList;
    void* ownedData;
    BSFixedString rootName;
};

BSLightingShaderProperty::~BSLightingShaderProperty()
{
    if ((flags & 0x400000) > 0) {
        void* data = ownedData;
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(data, false);
    }
    BSRenderPass* pass = depthPass;
    if (pass) {
        FUN_14287d350(pass);
        FUN_14287d600(pass, 0x58);
    }
}
}   // namespace f4m_1427cc9f0
