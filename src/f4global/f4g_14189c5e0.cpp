#include "f4_common.h"

class hkbStateMachine;
void FUN_14189c5e0(uint8_t *self,uint8_t *a1,int a2,int a3,int a4, bool a5,bool a6,uint8_t *a7, uint8_t *a8);
class hkbStateMachine {
public:
    int getStateIndex(int) const;
};

void FUN_14189c300(uint8_t *, uint8_t *, short, int, int, bool, bool, bool, uint8_t *, uint8_t *);

void FUN_14189c5e0(uint8_t *self,uint8_t *a1,int a2,int a3,int a4, bool a5,bool a6,uint8_t *a7, uint8_t *a8)
{
    int v1;

    v1 = ((::hkbStateMachine *)(self))->getStateIndex(a3);
    FUN_14189c300 (self,a1,(short)v1,a2,a4,a5,a6,false,a7,a8);
    FUN_14189c300(self,a1,-1,a2,a4,a5,a6,true,a7,a8);
    return;
}
