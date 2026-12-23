// src/f4staging/f4blk_1407b0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>

// @f4 0x1407b1290
namespace f4m_1407b1290 {
// src: PC_PDB_2019 0x1407b1290

class ScrapHeap
{
public:
    void* Allocate(size_t bytes, size_t alignment);
    void Deallocate(void* memory);
};

extern "C" unsigned int DAT_1438cce00;
extern "C" char DAT_1438cc980[];
extern "C" __declspec(thread) unsigned int DAT_146a8c9c0;
class MemoryManager
{
public:
    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    ScrapHeap* GetThreadScrapHeap();
protected:
    static void UpdateInitState(char*, unsigned int*);
};

class ScopedMemoryContext
{
public:
    ScopedMemoryContext(unsigned int next) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = next; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = previous; }
private:
    unsigned int previous;
};

namespace BSUtilities
{
    float FUN_141c94520(unsigned short);
    unsigned short FUN_141c94510(float);
    inline float ConvertHalfToFloat(unsigned short value) { return FUN_141c94520(value); }
    inline unsigned short ConvertFloatToHalf(float value) { return FUN_141c94510(value); }
}

class BSMultiStreamInstanceTriShape
{
    struct VirtualTable
    {
        void* inherited[70];
        unsigned int (*addGroup)(BSMultiStreamInstanceTriShape*, unsigned int, unsigned short*, unsigned int, float);
    };
    const VirtualTable* table;

public:
    unsigned int AddGroup(unsigned int count, unsigned short* data, unsigned int stride, float bound)
    {
        return table->addGroup(this, count, data, stride, bound);
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int index) { return static_cast<T*>(this->data)[index]; }
};

template<class T> class NiPointer
{
public:
    T* operator->() const { return object; }
private:
    T* object;
};

struct TreeTypeData
{
    unsigned int id;
    float width, height;
    unsigned char other[28];
};
extern "C" TreeTypeData* DAT_145a1cbf0;
extern "C" unsigned int DAT_145a1cc00;

class BGSDistantTreeBlock
{
public:
    struct InstanceData
    {
        unsigned int id;
        unsigned short x, y, z, rotation, scale;
        bool hidden;
        unsigned char padding;
    };
    struct TreeGroup
    {
        NiPointer<BSMultiStreamInstanceTriShape> spGeometry;
        BSTArray<InstanceData, BSTArrayHeapAllocator> Instances;
        unsigned int uiNum;
        bool bShaderPropertyUpToDate;
        unsigned char ucTreeType;
    };
private:
    void SetupInstanceVB(TreeGroup& aGroup);
    unsigned char blockData[0x82];
    bool bAllVisible;
    unsigned char tail[5];
};

static_assert(sizeof(BGSDistantTreeBlock::InstanceData) == 16, "packed instance");
static_assert(sizeof(BGSDistantTreeBlock::TreeGroup) == 40, "group layout");
static_assert(sizeof(BGSDistantTreeBlock) == 136, "block layout");

void BGSDistantTreeBlock::SetupInstanceVB(TreeGroup& aGroup)
{
    ScopedMemoryContext context(83);
    const unsigned int count = aGroup.Instances.size < 75 ? aGroup.Instances.size : 75;
    ScrapHeap* heap = MemoryManager::GetSingleton()->GetThreadScrapHeap();
    unsigned short* data = static_cast<unsigned short*>(heap->Allocate(size_t(count) * 32, 8));
    float largestScale = 0.1f;
    for (unsigned int i = 0; i < count; ++i)
    {
        const InstanceData& instance = aGroup.Instances[i];
        unsigned short* target = data + i * 16;
        bool hidden = bAllVisible ? false : instance.hidden;
        target[0] = instance.x;
        target[1] = instance.y;
        target[2] = instance.z;
        target[3] = static_cast<unsigned short>(hidden ? 0u : instance.scale);
        target[4] = BSUtilities::ConvertFloatToHalf(cosf(BSUtilities::ConvertHalfToFloat(instance.rotation)));
        target[5] = BSUtilities::ConvertFloatToHalf(sinf(BSUtilities::ConvertHalfToFloat(instance.rotation)));
        target[6] = target[7] = 0;
        memset(target + 7, 0, 8 * sizeof(unsigned short));
        const float scale = BSUtilities::ConvertHalfToFloat(instance.scale);
        largestScale = largestScale > scale ? largestScale : scale;
    }
    const TreeTypeData& tree = aGroup.ucTreeType >= DAT_145a1cc00 ? DAT_145a1cbf0[0] : DAT_145a1cbf0[aGroup.ucTreeType];
    float width = tree.width;
    float height = tree.height;
    float extent = height > width ? height : width;
    aGroup.spGeometry->AddGroup(count, data, 16, extent * largestScale);
    heap->Deallocate(data);
    aGroup.bShaderPropertyUpToDate = true;
}
}   // namespace f4m_1407b1290
