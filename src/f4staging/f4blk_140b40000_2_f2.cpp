// src/f4staging/f4blk_140b40000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x140b42800
namespace f4m_140b42800 {
extern BSFixedString DAT_145a674e8;     // BodyCameraRotationSC
extern const float DAT_142c48d60;       // 1.0f

class IAnimationGraphManagerHolder
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18();
    virtual bool GetGraphVariableFloat(const BSFixedString& asVariable, float& afOut) const;
    bool SetGraphVariable(const BSFixedString& asVariable, float afValue);
};

class PlayerCharacter
{
public:
    char pad00[0x1a];
    unsigned char formType;                 // 0x1a
    char pad1b[0x48 - 0x1b];
    IAnimationGraphManagerHolder animGraphHolder;   // 0x48
};

extern PlayerCharacter* DAT_145a67400;

class LooksMenu
{
protected:
    void MoveAroundBody(float aDelta);
};

// src: PC_PDB_2019 0x140b42800
void LooksMenu::MoveAroundBody(float aDelta)
{
    PlayerCharacter* player = DAT_145a67400->formType == 0x41 ? DAT_145a67400 : 0;
    float frotation;
    player->animGraphHolder.GetGraphVariableFloat(DAT_145a674e8, frotation);
    frotation += aDelta;
    if (frotation > DAT_142c48d60)
        frotation = DAT_142c48d60;
    else if (frotation < 0.0f)
        frotation = 0.0f;
    player->animGraphHolder.SetGraphVariable(DAT_145a674e8, frotation);
}
}   // namespace f4m_140b42800

// @f4 0x140b42890
namespace f4m_140b42890 {
extern float DAT_145a67434;
extern float DAT_145a67438;
extern float DAT_14377e2f0;
extern float DAT_14377e2c0;
extern float DAT_14377e308;
extern float DAT_14377e2d8;

void FUN_140b422c0();

void FUN_140b42890(void* self, float dx, float dy)
{
    float x = DAT_145a67434 - dx;
    float y = DAT_145a67438 + dy;
    DAT_145a67434 = x;
    DAT_145a67438 = y;
    if (x > DAT_14377e2f0)
        DAT_145a67434 = DAT_14377e2f0;
    else if (x < DAT_14377e2c0)
        DAT_145a67434 = DAT_14377e2c0;
    if (y > DAT_14377e308)
        DAT_145a67438 = DAT_14377e308;
    else if (y < DAT_14377e2d8)
        DAT_145a67438 = DAT_14377e2d8;
    FUN_140b422c0();
}
}   // namespace f4m_140b42890
