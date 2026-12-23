#include "f4_common.h"

class AIProcess;
enum PACKAGE_PROCEDURE_TYPE {};
class Procedure;
class AIProcess {
public:
    void SetProcedureIndexRunning(int ainumb);
    int GetRunOnceProcedureIndex() const;
};
class Procedure {
public:
    static int GetProcedureCount(::PACKAGE_PROCEDURE_TYPE);
};

int64_t FUN_140e72b90(uint8_t *);
int64_t FUN_140e72bb0(uint8_t *);
uint8_t FUN_140e72cb0(uint8_t *, int);

// src: PC_PDB_2019 0x140e2a770
void AIProcess::SetProcedureIndexRunning(int ainumb)
{
    uint8_t *self = (uint8_t *)this;
    int v1;
    int v2;
    int64_t v3;
    int64_t v4;

    while(true) {
        v3 = FUN_140e72bb0(self);
        if (v3 == 0) {
            v3 = *(int64_t *)(self + 0x20);
        }
        v4 = FUN_140e72bb0(self);
        if (v4 != 0) {
            FUN_140e72cb0(self,ainumb);
        }
        else {
            *(int *)(self + 0x34) = ainumb;
        }
        if (v3 == 0) break;
        v1 = ::Procedure::GetProcedureCount((::PACKAGE_PROCEDURE_TYPE)(*(uint32_t *)(v3 + 0xc0)));
        v3 = FUN_140e72b90(self);
        if (v3 != 0) {
            v2 = ((::AIProcess *)(self))->GetRunOnceProcedureIndex();
        }
        else {
            v2 = *(int *)(self + 0x34);
        }
        if (v2 < v1) {
            return;
        }
        ainumb = v1 + -1;
    }
    return;
}
