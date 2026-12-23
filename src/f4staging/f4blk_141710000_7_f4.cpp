// src/f4staging/f4blk_141710000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include <new>
#include "BSTArray.h"

// @f4 0x141717890
namespace f4m_141717890 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_141717890
{
    explicit ScopedMemoryContext_141717890(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141717890() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct Manager_141717890
{
    char pad00[0x18];
    char member18[0x30];
    char member48[0x10];
};

class Listener_141717890
{
public:
    virtual ~Listener_141717890();
};

void FUN_141719090(void* member) throw();
void FUN_141719150(void* member) throw();

extern Manager_141717890* DAT_145b05778;
extern Listener_141717890* DAT_145b05780;

void FUN_141717890()
{
    ScopedMemoryContext_141717890 memoryContext(0x73);
    Manager_141717890* manager = DAT_145b05778;
    if (manager)
    {
        FUN_141719090(manager->member48);
        FUN_141719150(manager->member18);
        DAT_145b05778 = 0;
    }
    if (DAT_145b05780)
    {
        DAT_145b05780->~Listener_141717890();
        DAT_145b05780 = 0;
    }
}
}   // namespace f4m_141717890

// @f4 0x141717fd0
namespace f4m_141717fd0 {
// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    // src: PC_PDB_2019
    template <class A1>
    void ConstructItems(uint32_t index, uint32_t count, A1 first);
};

// A counted Havok reference; this copy constructor is shared by several element types.  src: PC_PDB_2019
struct hkRefPtr_1418843d0 {
    hkRefPtr_1418843d0(const hkRefPtr_1418843d0& other);

    void* object;
};

// src: PC_PDB_2019
struct LoadedBehavior {
    hkRefPtr_1418843d0 graph;
};

// Copy-constructs count elements starting at index.
// src: PC_PDB_2019 0x141717fd0
template <>
template <>
void BSTArray<LoadedBehavior, BSScrapArrayAllocator>::ConstructItems<const LoadedBehavior&>(uint32_t index, uint32_t count, const LoadedBehavior& first)
{
    LoadedBehavior* item = static_cast<LoadedBehavior*>(data) + index;
    for (uint32_t i = 0; i < count; ++i) {
        new (item) LoadedBehavior(first);
        ++item;
    }
}
}   // namespace f4m_141717fd0
