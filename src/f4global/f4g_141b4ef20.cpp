#include "f4_common.h"
typedef uint64_t vfunc_t(...);

enum ARCHIVE_TYPE {};
class ArchiveFile;
class ArchiveManager;
class FileFinder;
class MemoryManager;
void * AllocateDefaultAlignedBytes(unsigned __int64);
uint8_t * FUN_141b4ef20(char *a1,uint32_t a2,uint32_t a3,uint32_t a4);
class ArchiveManager {
public:
    static ::ArchiveFile * GetFile(char const *, unsigned int, ::ARCHIVE_TYPE);
};
class FileFinder {
public:
    enum FILE_LOCATION {};
public:
    ::FileFinder::FILE_LOCATION Exist(char const *, char *, unsigned int, unsigned int);
};
class MemoryManager {
    friend uint8_t * ::FUN_141b4ef20(char *a1,uint32_t a2,uint32_t a3,uint32_t a4);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint8_t * DAT_145be8060;

uint64_t FUN_141b54c50(uint8_t *, char *, uint32_t, uint64_t, bool);

uint8_t * FUN_141b4ef20(char *a1,uint32_t a2,uint32_t a3,uint32_t a4)
{
    uint32_t FVar1;
    uint8_t *v2;
    uint8_t *v3;
    char s318 [784];

    v3 = (uint8_t *)0x0;
    if (DAT_145be8060 != (uint8_t *)0x0) {
        if (a2 == 1) {
            if (DAT_1438cce00 != 2) {
                ::MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            v2 = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x1b0, 0, false)));
            if (v2 != (uint8_t *)0x0) {
                v3 = (uint8_t *)FUN_141b54c50(v2,a1,1,(uint64_t)a3,false);
            }
        }
        else {
            FVar1 = ((uint32_t)(((::FileFinder *)(DAT_145be8060))->Exist((char const *)(a1), s318, 0, a4)));
            if (FVar1 != 0) {
                if (FVar1 == 2) {
                    v3 = (uint8_t *)((uint8_t *)(::ArchiveManager::GetFile((char const *)(s318), a3, (::ARCHIVE_TYPE)(a4))));
                }
                else {
                    v2 = ((uint8_t *)(::AllocateDefaultAlignedBytes(0x1b0)));
                    if (v2 != (uint8_t *)0x0) {
                        v3 = (uint8_t *)FUN_141b54c50(v2,s318,a2,(uint64_t)a3,false);
                    }
                    (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)v3 + 0x48)))(v3,0,0);
                }
            }
        }
    }
    return v3;
}
