#include "f4_common.h"
#include "Setting.h"

// src: PC_PDB_2019 0x140abbd60
// Game/Interface/HUD/HUDRolloverModel.cpp: lambda that picks the rollover's display name.

class GameSettingCollection;
extern SettingT<GameSettingCollection> sHUDDrink;

class TESObjectREFR
{
public:
    const char* GetDisplayFullName();
};

class BSFixedString
{
public:
    const char* c_str() const { return data ? data : ""; }

    const char* data;
};

// A value computed on first use and cached.
template <class F>
class BSTCachedCalculation
{
public:
    bool& operator()()
    {
        if (!bCalculated)
        {
            value = func();
            if (!bCalculated)
                bCalculated = true;
        }
        return value;
    }

    bool value;        // 0x00
    bool bCalculated;  // 0x01
    F    func;         // 0x08
};

struct FUN_140ab9ea0_Lambda;
struct FUN_140ab9470_Lambda;
bool FUN_140ab9ea0(FUN_140ab9ea0_Lambda* lambda);
bool FUN_140ab9470(FUN_140ab9470_Lambda* lambda);

struct FUN_140ab9ea0_Lambda
{
    bool operator()() { return FUN_140ab9ea0(this); }
    void* pCapture;
};

struct FUN_140ab9470_Lambda
{
    bool operator()() { return FUN_140ab9470(this); }
    void* pCapture;
};

struct ShowRolloverCalculation
{
    bool operator()();
};
template <>
bool& BSTCachedCalculation<ShowRolloverCalculation>::operator()();

// Cached calculations whose lambda types have no names in the symbols.
struct FUN_140ac6420_Calc;
struct FUN_140ac8be0_Calc;
struct FUN_140ac8470_Calc;
struct FUN_140ac7e70_Calc;
TESObjectREFR*& FUN_140ac6420(FUN_140ac6420_Calc* calc);
BSFixedString&  FUN_140ac8be0(FUN_140ac8be0_Calc* calc);
bool&           FUN_140ac8470(FUN_140ac8470_Calc* calc);
BSFixedString&  FUN_140ac7e70(FUN_140ac7e70_Calc* calc);

// The lambda's captures, in order.
struct FUN_140abbd60_Lambda
{
    BSTCachedCalculation<FUN_140ab9ea0_Lambda>*    pShowDrink;      // 0x00
    BSTCachedCalculation<FUN_140ab9470_Lambda>*    pShowRefName;       // 0x08
    FUN_140ac6420_Calc*                            pRef;              // 0x10
    BSTCachedCalculation<ShowRolloverCalculation>* pShowRollover;     // 0x18
    FUN_140ac8be0_Calc*                            pRolloverName;     // 0x20
    FUN_140ac8470_Calc*                            pShowOtherName;       // 0x28
    FUN_140ac7e70_Calc*                            pOtherName;          // 0x30

    const char* FUN_140abbd60();
};

const char* FUN_140abbd60_Lambda::FUN_140abbd60()
{
    if ((*pShowDrink)())
        return sHUDDrink.uValue.str;
    if ((*pShowRefName)())
        return FUN_140ac6420(pRef)->GetDisplayFullName();
    if ((*pShowRollover)())
        return FUN_140ac8be0(pRolloverName).c_str();
    if (FUN_140ac8470(pShowOtherName))
        return FUN_140ac7e70(pOtherName).c_str();
    return nullptr;
}
