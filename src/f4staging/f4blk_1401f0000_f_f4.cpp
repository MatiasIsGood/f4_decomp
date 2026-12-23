// src/f4staging/f4blk_1401f0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1401ff400
namespace f4m_1401ff400 {
// Interned string handle; its constructor is the game's.
class BSFixedString
{
public:
    BSFixedString() : pData(0) {}
    BSFixedString(const char* a_cstr);

    const void* pData;              // 0x00
};

class NiObjectNET;
class NiExtraData;

// What a ForEach call tells its array: go on or stop.
enum ForEachResult
{
};

// src: PDB 1.10.155
// The filter a ForEachParent call applies: the keyword a parent must carry (none when empty), and where the answer goes.
struct ForEachParentFilterFunctor
{
    ForEachParentFilterFunctor(const BSFixedString* a_pName, bool** a_ppResult)
        : pName(a_pName), ppResult(a_ppResult)
    {
    }

    const BSFixedString* pName;     // 0x00
    bool** ppResult;                // 0x08
};

// src: PDB 1.10.155
// The parent links of a workshop object.
class ConnectPointArray
{
public:
    ForEachResult ForEachParent(const ForEachParentFilterFunctor& a_functor) const;
};

// Extra data that hangs on a scene graph object.
class NiExtraData
{
public:
    void* unk00;                    // 0x00
    void* unk08;                    // 0x08
    void* unk10;                    // 0x10
    ConnectPointArray unk18;        // 0x18
};

// A scene graph object with a name; extra data hangs on it.
class NiObjectNET
{
public:
    // src: PC_PDB_2019 0x141b97a10
    NiExtraData* GetExtraData(const BSFixedString& a_name) const;
};

// src: PC_PDB_2019 0x1401ff400 (class name and bases; the virtuals before the one called here are not named yet)
class TESObjectREFR
{
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot00A();
    virtual void Slot00B();
    virtual void Slot00C();
    virtual void Slot00D();
    virtual void Slot00E();
    virtual void Slot00F();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot01A();
    virtual void Slot01B();
    virtual void Slot01C();
    virtual void Slot01D();
    virtual void Slot01E();
    virtual void Slot01F();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot02A();
    virtual void Slot02B();
    virtual void Slot02C();
    virtual void Slot02D();
    virtual void Slot02E();
    virtual void Slot02F();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot03A();
    virtual void Slot03B();
    virtual void Slot03C();
    virtual void Slot03D();
    virtual void Slot03E();
    virtual void Slot03F();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot04A();
    virtual void Slot04B();
    virtual void Slot04C();
    virtual void Slot04D();
    virtual void Slot04E();
    virtual void Slot04F();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot05A();
    virtual void Slot05B();
    virtual void Slot05C();
    virtual void Slot05D();
    virtual void Slot05E();
    virtual void Slot05F();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot06A();
    virtual void Slot06B();
    virtual void Slot06C();
    virtual void Slot06D();
    virtual void Slot06E();
    virtual void Slot06F();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot07A();
    virtual void Slot07B();
    virtual void Slot07C();
    virtual void Slot07D();
    virtual void Slot07E();
    virtual void Slot07F();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot08A();
    virtual void Slot08B();
    virtual NiObjectNET* Slot08C() const;
};

extern BSFixedString DAT_146542bc0;        // name of the extra data that holds the parent links
extern unsigned int DAT_1458e0b08;         // guard of parentNameStr
extern BSFixedString DAT_1458e0b00;        // parentNameStr
extern void FUN_142b60290();               // destructor of parentNameStr

namespace
{
    // src: PC_PDB_2019 0x1401ff400
    bool HasSnapPoints(const TESObjectREFR* apRefr)
    {
        bool bresult = false;
        BSFixedString parentKeyword;
        bool* pbresult = &bresult;

        if (apRefr)
        {
            NiObjectNET* pObject = apRefr->Slot08C();
            if (pObject)
            {
                NiExtraData* pExtra = pObject->GetExtraData(DAT_146542bc0);
                if (!pExtra)
                    return bresult;

                // Q14: initialisation of the local static parentNameStr, written out.
                unsigned int flags = DAT_1458e0b08;
                if ((flags & 1) == 0)
                {
                    flags |= 1;
                    DAT_1458e0b08 = flags;
                    new (&DAT_1458e0b00) BSFixedString("WorkshopConnectPoints");
                    atexit(FUN_142b60290);
                }

                ForEachParentFilterFunctor functor(&parentKeyword, &pbresult);
                pExtra->unk18.ForEachParent(functor);
                return bresult;
            }
            else
            {
                return bresult;
            }
        }
        return false;
    }
}
}   // namespace f4m_1401ff400
