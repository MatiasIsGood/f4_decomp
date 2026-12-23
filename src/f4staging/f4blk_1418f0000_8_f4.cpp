// src/f4staging/f4blk_1418f0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1418f83f0
namespace f4m_1418f83f0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);   // 0x20
};

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get();
};
extern hkMemoryAllocator DAT_14382a4d0;
inline hkMemoryAllocator& hkContainerHeapAllocator::get() { return DAT_14382a4d0; }

template <class T, class A>
class hkArray
{
public:
    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            A::get().bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * (int)sizeof(T));
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hknpSimulationThreadContext;
class hknpWorld;
class hknpConstraint;
class hknpCsAtomJacGrid;
class hknpCdPairStream;
template <class T> class hkBlockStream;

namespace hknpConstraintAtomSolverSetup
{
    struct ConstraintState { void* p; };

    struct ConstraintStates : public hkArray<ConstraintState, hkContainerHeapAllocator>
    {
        ConstraintStates();
        char m_pad[8];
        void init(const hknpWorld* world, const hknpConstraint* constraint, int numSteps);
    };

    void buildJacobiansMt(const hknpSimulationThreadContext& tl, hknpWorld* world, hknpConstraint* constraint,
                          const hkArray<ConstraintState, hkContainerHeapAllocator>& states, int first, int last,
                          hknpCsAtomJacGrid& grid, hkBlockStream<unsigned char>* stream,
                          hkBlockStream<unsigned char>* tempsStream, hknpCdPairStream* activeStream);

    void buildJacobianMt(const hknpSimulationThreadContext& tl, hknpWorld* world, hknpConstraint* constraint,
                         hknpCsAtomJacGrid& grid, hkBlockStream<unsigned char>* stream,
                         hkBlockStream<unsigned char>* tempsStream, hknpCdPairStream* activeStream);
}

// src: PC_PDB_2019 0x1418f83f0
void hknpConstraintAtomSolverSetup::buildJacobianMt(const hknpSimulationThreadContext& tl, hknpWorld* world, hknpConstraint* constraint,
                                                    hknpCsAtomJacGrid& grid, hkBlockStream<unsigned char>* stream,
                                                    hkBlockStream<unsigned char>* tempsStream, hknpCdPairStream* activeStream)
{
    ConstraintStates states;
    states.init(world, constraint, 1);
    buildJacobiansMt(tl, world, constraint, states, 0, states.m_size - 1, grid, stream, tempsStream, activeStream);
}
}   // namespace f4m_1418f83f0
