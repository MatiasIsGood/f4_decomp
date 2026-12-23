// src/f4staging/f4blk_141b30000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141b33130
namespace f4m_141b33130 {
extern unsigned char DAT_145b5cdf0;

// src: PDB 1.10.155
struct ScePadAnalogStick
{
  unsigned char x;
  unsigned char y;
};

struct ScePadAnalogButtons
{
  unsigned char l2;
  unsigned char r2;
  unsigned char padding[2];
};

struct SceFQuaternion
{
  float x;
  float y;
  float z;
  float w;
};

struct SceFVector3
{
  float x;
  float y;
  float z;
};

struct ScePadTouch
{
  unsigned __int16 x;
  unsigned __int16 y;
  unsigned char id;
  unsigned char reserve[3];
};

struct ScePadTouchData
{
  unsigned char touchNum;
  unsigned char reserve[7];
  ScePadTouch touch[2];
};

struct ScePadExtensionUnitData
{
  unsigned int extensionUnitId;
  unsigned char reserve[1];
  unsigned char dataLength;
  unsigned char data[10];
};

struct ScePadData
{
  unsigned int buttons;
  ScePadAnalogStick leftStick;
  ScePadAnalogStick rightStick;
  ScePadAnalogButtons analogButtons;
  SceFQuaternion orientation;
  SceFVector3 acceleration;
  SceFVector3 angularVelocity;
  ScePadTouchData touchData;
  bool connected;
  unsigned __int64 timestamp;
  ScePadExtensionUnitData extensionUnitData;
  unsigned __int8 connectedCount;
  unsigned char reserve[2];
  unsigned char deviceUniqueDataLen;
  unsigned char deviceUniqueData[12];
};

// src: reasoned - the state of one pad report decoded by the pad library
struct PadTouch
{
  unsigned char id;
  unsigned char reserve;
  unsigned __int16 x;
  unsigned __int16 y;
};

struct PadRawData
{
  unsigned __int64 timestamp;
  unsigned int unk08;
  int buttons;
  unsigned char leftX;
  unsigned char leftY;
  unsigned char rightX;
  unsigned char rightY;
  unsigned char brake;
  unsigned char throttle;
  unsigned char unk16;
  unsigned char unk17;
  unsigned char unk18;
  unsigned char touchNum;
  PadTouch touch[2];
  unsigned char reserve26[0x2e];
  SceFVector3 angularVelocity;
  SceFVector3 acceleration;
  unsigned int unk6c;
  SceFQuaternion orientation;
};

struct Device
{
  unsigned char unk00;
  unsigned char connectedCount;
  unsigned char reserve02[0x4a];
  unsigned char connected;
  unsigned char reserve4d[0xfb];
  PadRawData* padData;
};

void FUN_141b329e0(ScePadData* data);
int FUN_141b34a90(int handle);
int FUN_141b34ff0(int handle, Device** device, char wait);
int FUN_141b357e0();
void FUN_141b35810();
void FUN_141b359d0(int handle, unsigned int* filter);
void FUN_141b35a00(SceFVector3* value);
void FUN_141b35a10(SceFVector3* value);
void FUN_141b35a20(SceFQuaternion* value);
char FUN_141b37c90();

// src: PDB 1.10.155
int scePadReadState(int handle, ScePadData* data)
{
  unsigned int motionFilter;
  Device* device;

  if (!DAT_145b5cdf0)
    return 0x80920005;
  if (!data)
    return 0x80920001;
  if (FUN_141b357e0() != 0)
    return 0x809200ff;
  if (FUN_141b34a90(handle) < 0)
  {
    FUN_141b35810();
    return 0x80920003;
  }
  FUN_141b329e0(data);
  if (FUN_141b34ff0(handle, &device, 1) == 0)
  {
    FUN_141b359d0(handle, &motionFilter);
    if (device->padData)
    {
      if (FUN_141b37c90())
        data->buttons = device->padData->buttons;
      else
        data->buttons = device->padData->buttons & 0xFFFEFFFE;
      data->leftStick.x = device->padData->leftX;
      data->leftStick.y = device->padData->leftY;
      data->rightStick.x = device->padData->rightX;
      data->rightStick.y = device->padData->rightY;
      data->analogButtons.r2 = device->padData->throttle;
      data->analogButtons.l2 = device->padData->brake;
      if (device->connected == 1 && (motionFilter & 8) != 0)
      {
        data->orientation = device->padData->orientation;
        data->acceleration.x = device->padData->acceleration.x;
        data->acceleration.y = device->padData->acceleration.y;
        data->acceleration.z = device->padData->acceleration.z;
        data->angularVelocity.x = device->padData->angularVelocity.x;
        data->angularVelocity.y = device->padData->angularVelocity.y;
        data->angularVelocity.z = device->padData->angularVelocity.z;
      }
      else
      {
        FUN_141b35a20(&data->orientation);
        FUN_141b35a00(&data->acceleration);
        FUN_141b35a10(&data->angularVelocity);
      }
      data->connected = true;
      data->connectedCount = device->connectedCount;
      data->timestamp = device->padData->timestamp;
      PadRawData* raw = device->padData;

      data->touchData.touchNum = raw->touchNum > 2 ? 2 : raw->touchNum;

      for (int i = 0; i < raw->touchNum; i++)
      {
        data->touchData.touch[i].x = raw->touch[i].x;
        data->touchData.touch[i].y = raw->touch[i].y;
        data->touchData.touch[i].id = raw->touch[i].id;
      }
    }
  }
  FUN_141b35810();
  return 0;
}
}   // namespace f4m_141b33130

// @f4 0x141b33380
namespace f4m_141b33380 {
extern "C" int FUN_141b357e0();
extern "C" int FUN_141b34a90(int id);
extern "C" int FUN_141b34020(int id);
extern "C" void FUN_141b35810();
extern "C" uint8_t DAT_145b5cdf0;

extern "C" int FUN_141b33380(int id)
{
    if (DAT_145b5cdf0 == 0) {
        return 0x80920005;
    }
    if (FUN_141b357e0() != 0) {
        return 0x809200ff;
    }
    if (FUN_141b34a90(id) < 0) {
        FUN_141b35810();
        return 0x80920003;
    }
    int result = FUN_141b34020(id);
    if (result < 0) {
        FUN_141b35810();
        return 0x809200ff;
    }
    FUN_141b35810();
    return result;
}
}   // namespace f4m_141b33380

// @f4 0x141b333f0
namespace f4m_141b333f0 {
extern "C" int FUN_141b357e0();
extern "C" int FUN_141b34a90(int id);
extern "C" void FUN_141b35810();
extern "C" int FUN_141b34ff0(int id, void** out, bool flag);
extern "C" void FUN_141b35a20(uint8_t* p);
extern "C" uint8_t DAT_145b5cdf0;

extern "C" int FUN_141b333f0(int id)
{
    void* out = nullptr;
    if (DAT_145b5cdf0 == 0) {
        return 0x80920005;
    }
    if (FUN_141b357e0() != 0) {
        return 0x809200ff;
    }
    if (FUN_141b34a90(id) < 0) {
        FUN_141b35810();
        return 0x80920003;
    }
    if (FUN_141b34ff0(id, &out, true) == 0) {
        FUN_141b35a20(reinterpret_cast<uint8_t*>(out) + 0x118);
    }
    FUN_141b35810();
    return 0;
}
}   // namespace f4m_141b333f0

// @f4 0x141b33480
namespace f4m_141b33480 {
extern "C" char DAT_145b5cdf0;
extern "C" int FUN_141b357e0();
extern "C" int FUN_141b34a90(int id);
extern "C" void FUN_141b35810();
extern "C" int FUN_141b359d0(int id, int* out);
extern "C" int FUN_141b35a30(int id, int flags);

extern "C" int FUN_141b33480(int id, uint8_t enable)
{
    if (DAT_145b5cdf0 == 0) {
        return 0x80920005;
    }
    if (FUN_141b357e0() != 0) {
        return 0x809200ff;
    }
    if (FUN_141b34a90(id) < 0) {
        FUN_141b35810();
        return 0x80920003;
    }
    int flags;
    if (FUN_141b359d0(id, &flags) < 0) {
        FUN_141b35810();
        return 0x809200ff;
    }
    if (enable != 0) {
        flags |= 2;
    } else {
        flags &= 0xfffffffd;
    }
    if (FUN_141b35a30(id, flags) < 0) {
        FUN_141b35810();
        return 0x809200ff;
    }
    FUN_141b35810();
    return 0;
}
}   // namespace f4m_141b33480

// @f4 0x141b33530
namespace f4m_141b33530 {
extern "C" int FUN_141b357e0();
extern "C" int FUN_141b34a90(int a);
extern "C" int FUN_141b34340(int a, void* b);
extern "C" void FUN_141b35810();
extern "C" uint8_t DAT_145b5cdf0;

extern "C" int FUN_141b33530(int a, uint8_t* b)
{
    if (DAT_145b5cdf0 == 0) {
        return 0x80920005;
    }
    if (b == nullptr) {
        return 0x80920001;
    }
    if (b[0] < 0xd && b[1] < 0xd && b[2] < 0xd) {
        return 0x80920006;
    }
    if (FUN_141b357e0() != 0) {
        return 0x809200ff;
    }
    if (FUN_141b34a90(a) < 0) {
        FUN_141b35810();
        return 0x80920003;
    }
    int r = FUN_141b34340(a, b);
    if (r < 0) {
        FUN_141b35810();
        return 0x809200ff;
    }
    FUN_141b35810();
    return r;
}
}   // namespace f4m_141b33530

// @f4 0x141b335f0
namespace f4m_141b335f0 {
extern "C" int FUN_141b357e0();
extern "C" int FUN_141b34a90(uint32_t id);
extern "C" int FUN_141b359d0(uint32_t id, uint32_t* out);
extern "C" int FUN_141b35a60(uint32_t id, uint32_t value);
extern "C" int FUN_141b35a30(uint32_t id, uint32_t value);
extern "C" void FUN_141b35810();
extern "C" uint8_t DAT_145b5cdf0;

extern "C" int FUN_141b335f0(uint32_t id, uint8_t enable)
{
    if (DAT_145b5cdf0 == 0) {
        return 0x80920005;
    }
    if (FUN_141b357e0() != 0) {
        return 0x809200ff;
    }
    if (FUN_141b34a90(id) < 0) {
        FUN_141b35810();
        return 0x80920003;
    }
    uint32_t value;
    if (FUN_141b359d0(id, &value) < 0) {
        FUN_141b35810();
        return 0x809200ff;
    }
    if (enable != 0) {
        value |= 8;
    } else {
        value &= 0xfffffff7U;
        FUN_141b35a60(id, 9);
    }
    if (FUN_141b35a30(id, value) < 0) {
        FUN_141b35810();
        return 0x809200ff;
    }
    FUN_141b35810();
    return 0;
}
}   // namespace f4m_141b335f0

// @f4 0x141b336b0
namespace f4m_141b336b0 {
extern "C" int FUN_141b357e0();
extern "C" int FUN_141b34a90(uint32_t id);
extern "C" int FUN_141b35810();
extern "C" int FUN_141b359d0(uint32_t id, uint32_t* out);
extern "C" int FUN_141b35a30(uint32_t id, uint32_t value);
extern "C" uint8_t DAT_145b5cdf0;

extern "C" int FUN_141b336b0(uint32_t id, uint8_t flag)
{
    if (DAT_145b5cdf0 == 0) {
        return 0x80920005;
    }
    if (FUN_141b357e0() != 0) {
        return 0x809200ff;
    }
    if (FUN_141b34a90(id) < 0) {
        FUN_141b35810();
        return 0x80920003;
    }
    uint32_t value;
    if (FUN_141b359d0(id, &value) < 0) {
        FUN_141b35810();
        return 0x809200ff;
    }
    if (flag != 0) {
        value |= 4;
    } else {
        value &= 0xfffffffb;
    }
    if (FUN_141b35a30(id, value) < 0) {
        FUN_141b35810();
        return 0x809200ff;
    }
    FUN_141b35810();
    return 0;
}
}   // namespace f4m_141b336b0

// @f4 0x141b33760
namespace f4m_141b33760 {
struct Vibration
{
    uint8_t largeMotor;
    uint8_t smallMotor;
};

extern bool DAT_145b5cdf0;
int32_t FUN_141b357e0();
void FUN_141b35810();
int32_t FUN_141b34a90(int32_t controller);
int32_t FUN_141b34090(int32_t controller, uint8_t smallMotor, uint8_t largeMotor);

int32_t FUN_141b33760(int32_t controller, const Vibration* vibration)
{
    const int32_t notInitialized = static_cast<int32_t>(0x80920005u);
    const int32_t invalidArgument = static_cast<int32_t>(0x80920001u);
    const int32_t invalidController = static_cast<int32_t>(0x80920003u);
    const int32_t operationFailed = static_cast<int32_t>(0x809200ffu);

    if (!DAT_145b5cdf0)
    {
        return notInitialized;
    }
    if (!vibration)
    {
        return invalidArgument;
    }
    if (FUN_141b357e0() != 0)
    {
        return operationFailed;
    }
    if (FUN_141b34a90(controller) < 0)
    {
        FUN_141b35810();
        return invalidController;
    }
    const int32_t result = FUN_141b34090(controller, vibration->smallMotor, vibration->largeMotor);
    if (result < 0)
    {
        FUN_141b35810();
        return operationFailed;
    }
    FUN_141b35810();
    return result;
}
}   // namespace f4m_141b33760

// @f4 0x141b33810
namespace f4m_141b33810 {
extern unsigned char DAT_145b5cdf0;
void FUN_141b38620();

void FUN_141b33810()
{
    if (DAT_145b5cdf0 != 0)
    {
        FUN_141b38620();
        DAT_145b5cdf0 = 0;
    }
}
}   // namespace f4m_141b33810

// @f4 0x141b33830
namespace f4m_141b33830 {
extern "C" void FUN_141b40260(void* self, void* src, uint32_t size);
extern "C" void FUN_141b2fb80(void* self, void* src);
extern "C" void FUN_141b27a00(void* self, uint32_t flag);
extern "C" void FUN_141b40310(void* self);
extern "C" char DAT_142e0e800;
extern "C" void* DAT_1459da210;

extern "C" void FUN_141b33830(void* self)
{
    uint8_t buf[0x40];
    FUN_141b40260(buf, &DAT_142e0e800, 0x10F);
    FUN_141b2fb80(self, buf);
    FUN_141b27a00(DAT_1459da210, 1);
    FUN_141b40310(buf);
}
}   // namespace f4m_141b33830

// @f4 0x141b33c40
namespace f4m_141b33c40 {
void FUN_141b32a30(int count);

// src: reasoned layout: a count at +0xc
struct Object_141b33c40 {
    char unk00[0xc];
    int count;  // 0c
};

// src: reasoned; FUN_141b32a30 with the count when it is positive. Name unknown.
void FUN_141b33c40(const Object_141b33c40* object)
{
    int count = object->count;
    if (count > 0) {
        FUN_141b32a30(count);
    }
}
}   // namespace f4m_141b33c40

// @f4 0x141b33c60
namespace f4m_141b33c60 {
// src: PDB 1.10.155
__int64 FUN_142936d38(__int64, int, int);

// src: PDB 1.10.155
class BSPCOrbisGamepadDevice
{
public:
	// src: PDB 1.10.155
	char pad_0[0xB8];
	char PrevState[0x90];  // BSGamepadDevice::GamepadState<ScePadData>
	char CurrState[0x90];  // BSGamepadDevice::GamepadState<ScePadData>

	void ClearInputState();  // src: PDB 1.10.155
};

// src: PDB 1.10.155
void BSPCOrbisGamepadDevice::ClearInputState()
{
	FUN_142936d38((__int64)&this->PrevState, 0, 0x90);
	FUN_142936d38((__int64)&this->CurrState, 0, 0x90);
}
}   // namespace f4m_141b33c60

// @f4 0x141b33d10
namespace f4m_141b33d10 {
// Packs a red/green/blue colour into a zeroed four-byte colour and passes it with the device's id to the callee.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; ColorInput, PadColor and their fields are our own words.
struct ColorInput
{
    int32_t red;     // 0
    int32_t green;   // 4
    int32_t blue;    // 8
};

struct PadColor
{
    uint8_t red;
    uint8_t green;
    uint8_t blue;
    uint8_t unknown03;
};

void FUN_141b33530(int32_t deviceID, PadColor* color);

// src: RTTI (BSPCOrbisGamepadDevice, slot 9 of its vtable); deviceID after CommonLibF4 BSInputDeviceManager.h
// (BSInputDevice)
class BSPCOrbisGamepadDevice
{
public:
    void FUN_141b33d10(const ColorInput* color);

    uint8_t unknown000[0xC];
    int32_t deviceID;   // 0C
};

void BSPCOrbisGamepadDevice::FUN_141b33d10(const ColorInput* color)
{
    PadColor padColor = {};
    padColor.red = static_cast<uint8_t>(color->red);
    padColor.green = static_cast<uint8_t>(color->green);
    padColor.blue = static_cast<uint8_t>(color->blue);
    FUN_141b33530(deviceID, &padColor);
}
}   // namespace f4m_141b33d10

// @f4 0x141b33d50
namespace f4m_141b33d50 {
int FUN_141b33380(unsigned int a_handle);

// An object whose 32-bit handle at +0xC is passed to a library call that returns a status code.
struct HandleOwner
{
	void* unk00;
	int unk08;
	unsigned int m_handle;  // 0C

	int FUN_141b33d50();
};

// Runs the call on the object's handle and returns its status.
int HandleOwner::FUN_141b33d50()
{
	return FUN_141b33380(m_handle);
}
}   // namespace f4m_141b33d50

// @f4 0x141b33d60
namespace f4m_141b33d60 {
class BSPCOrbisGamepadDevice;

float FUN_141b2e5a0(float outLow, float outHigh, float inLow, float inHigh, float value);  // maps value from [inLow, inHigh] to [outLow, outHigh]

// src: modding community (NiClamp, inlined)
inline float ClampStick(float value, float low, float high)
{
    if (value > high) {
        return high;
    }
    if (!(value >= low)) {
        return low;
    }
    return value;
}

// src: RTTI (slot 12 of BSPCOrbisGamepadDevice's vtable); the function's name is not known. Turns the raw stick
// position (0..255 per axis) into [-1, 1] on both axes; the vertical axis is flipped.
void FUN_141b33d60(BSPCOrbisGamepadDevice* device, int x, int y, float* outX, float* outY)
{
    *outX = ClampStick(FUN_141b2e5a0(-1.0f, 1.0f, 0.0f, 255.0f, (float)x), -1.0f, 1.0f);
    *outY = ClampStick(FUN_141b2e5a0(-1.0f, 1.0f, 255.0f, 0.0f, (float)y), -1.0f, 1.0f);
}
}   // namespace f4m_141b33d60
