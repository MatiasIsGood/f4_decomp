#define NDEBUG
#include "f4_common.h"
#include "Setting.h"
#include <DirectXMath.h>

using namespace DirectX;

extern "C" const float DAT_142c49dd8;  // Pi

enum etWindType
{
    WIND_TYPE_PERIODIC = 0,
    WIND_TYPE_SMOOTH = 1,
    WIND_TYPE_TURBULENT = 2,
    WIND_TYPE_TURBULENT2 = 3
};

extern "C" __m128 DAT_143734450;  // PeriodicC
extern "C" __m128 DAT_143734460;  // SmoothC
extern "C" const __m128 DAT_142cebcf0;  // SmoothBC
extern SettingT<INISettingCollection> fFlutterTurbulentC0;
extern SettingT<INISettingCollection> fFlutterTurbulentC1;
extern SettingT<INISettingCollection> fFlutterTurbulentC2;
extern SettingT<INISettingCollection> fFlutterTurbulentC3;
extern SettingT<INISettingCollection> fFlutterTurbulentSinC0;
extern SettingT<INISettingCollection> fFlutterTurbulentSinC1;
extern SettingT<INISettingCollection> fFlutterTurbulentSinC2;
extern SettingT<INISettingCollection> fFlutterTurbulentSinC3;

// src: PC_PDB_2019 0x1406962f0
float GetWindNoise(float afTime, etWindType aeWindType)
{
    XMVECTOR TurbulentC = { fFlutterTurbulentC0.Float() * DAT_142c49dd8,
        fFlutterTurbulentC1.Float() * DAT_142c49dd8, fFlutterTurbulentC2.Float() * DAT_142c49dd8,
        fFlutterTurbulentC3.Float() * DAT_142c49dd8 };
    XMVECTOR TurbulentSinC = { fFlutterTurbulentSinC0.Float() * DAT_142c49dd8,
        fFlutterTurbulentSinC1.Float(), fFlutterTurbulentSinC2.Float(), fFlutterTurbulentSinC3.Float() };
    const XMVECTOR time = XMLoadFloat(&afTime);
    XMVECTOR noise;

    switch (aeWindType)
    {
    case WIND_TYPE_PERIODIC:
    {
        XMVECTOR sine, cosine;
        XMVectorSinCosEst(&sine, &cosine, XMVectorSplatX(time) * DAT_143734450);
        noise = XMVectorSplatZ(DAT_143734450) * sine + XMVectorSplatY(cosine);
        break;
    }
    case WIND_TYPE_SMOOTH:
    {
        XMVECTOR sine, cosine;
        XMVectorSinCosEst(&sine, &cosine, XMVectorSplatX(time) * DAT_143734460);
        XMVECTOR harmonics = XMVectorSplatZ(cosine) * cosine;
        noise = XMVectorSplatY(harmonics) * (cosine * cosine) + XMVectorSplatW(sine * DAT_142cebcf0);
        break;
    }
    case WIND_TYPE_TURBULENT:
    {
        XMVECTOR timeVector = XMVectorSplatX(time);
        const XMVECTOR cosinePhase = timeVector * TurbulentC;
        timeVector *= TurbulentSinC;
        const XMVECTOR cosine = XMVectorCosEst(cosinePhase);
        const XMVECTOR sine = XMVectorSinEst(timeVector);
        const XMVECTOR harmonics = (XMVectorSplatW(cosine) * XMVectorSplatZ(cosine)) * (XMVectorSplatY(cosine) * cosine);
        const XMVECTOR flutter = sine * XMVectorSplatY(TurbulentSinC);
        noise = flutter + harmonics;
        break;
    }
    case WIND_TYPE_TURBULENT2:
    {
        XMVECTOR sine = XMVectorSinEst(XMVectorSplatX(time) * TurbulentC) * XMVectorSplatW(TurbulentSinC);
        noise = (XMVectorSplatW(sine) + XMVectorSplatZ(sine)) + (XMVectorSplatY(sine) + sine);
        break;
    }
    default:
        noise = XMVectorSplatW(DAT_143734450);
        break;
    }
    XMStoreFloat(&afTime, noise);
    return afTime;
}
