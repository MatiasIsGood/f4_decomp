// src/f4staging/f4blk_141d90000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141d9fa00
namespace f4m_141d9fa00 {
// src: RTTI
class bhkICharOrientationController
{
public:
    bhkICharOrientationController() {}
    virtual ~bhkICharOrientationController();

    void FUN_141d9fa00();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void bhkICharOrientationController::FUN_141d9fa00()
{
    this->bhkICharOrientationController::bhkICharOrientationController();
}
}   // namespace f4m_141d9fa00

// @f4 0x141d9fa20
namespace f4m_141d9fa20 {
class bhkICharOrientationController;

// src: RTTI (slot 11 of bhkICharOrientationController's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141d9fa20(bhkICharOrientationController* object)
{
}
}   // namespace f4m_141d9fa20

// @f4 0x141d9fa30
namespace f4m_141d9fa30 {
class bhkICharOrientationController;

// src: RTTI (slot 12 of bhkICharOrientationController's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141d9fa30(bhkICharOrientationController* object)
{
}
}   // namespace f4m_141d9fa30

// @f4 0x141d9fa40
namespace f4m_141d9fa40 {
class bhkICharOrientationController;

// src: RTTI (slot 13 of bhkICharOrientationController's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141d9fa40(bhkICharOrientationController* object)
{
}
}   // namespace f4m_141d9fa40

// @f4 0x141d9fa50
namespace f4m_141d9fa50 {
class bhkICharOrientationController;

// src: RTTI (slot 14 of bhkICharOrientationController's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141d9fa50(bhkICharOrientationController* object)
{
}
}   // namespace f4m_141d9fa50

// @f4 0x141d9fa60
namespace f4m_141d9fa60 {
struct Object;

struct Object
{
    int m0; // +0x0
};

extern int DAT_146543e6c;
extern void* DAT_1458e0ad8;
void* FUN_141b41d40(void*, const char*);
void* FUN_141b41e60(void*);
unsigned char FUN_141d89040(void*, void*, void*);

bool FUN_141d9fa60(Object* apArg1)
{
    int tmp;
    void* value;
    void* result;
    unsigned char result2;
    void* result3;
    if (DAT_146543e6c == 0)
    {
        value = DAT_1458e0ad8;
        result = FUN_141b41d40(&tmp, "L_CHARBUMPER");
        result2 = FUN_141d89040(value, result, &DAT_146543e6c);
        result3 = FUN_141b41e60(&tmp);
        if (result2 == 0)
        {
            goto L_73;
        }
        apArg1->m0 = DAT_146543e6c;
        return (DAT_146543e6c != 0);
    }
    apArg1->m0 = DAT_146543e6c;
    L_73: ;
    return (DAT_146543e6c != 0);
}
}   // namespace f4m_141d9fa60
