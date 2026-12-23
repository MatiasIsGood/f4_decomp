#include "f4_common.h"
typedef uint64_t vfunc_t(...);

class MainMenu;
class MainMenu {
public:
    static void UpdateProfileSpecificData();
private:
    static bool CheckSaveDevice();
};

extern int64_t * DAT_145a68af0;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x1412a1c50
void MainMenu::UpdateProfileSpecificData()
{
    bool v2;

    MemoryContextScope ctx0(0x42);
    v2 = ::MainMenu::CheckSaveDevice();
    if ((v2) && (DAT_145a68af0 != (int64_t *)0x0)) {
        (*(vfunc_t *)(*(vfunc_t **)(*DAT_145a68af0 + 0xa8)))(DAT_145a68af0);
    }
    return;
}
