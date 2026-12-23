#include "f4_common.h"

struct TextureInfo {
    uint8_t type; // +0x0
    uint32_t dimension; // +0x4
    unsigned char permtail[12]; // +0x8
    __forceinline TextureInfo(const TextureInfo& rhs_) { type = rhs_.type; dimension = rhs_.dimension; memcpy(permtail, rhs_.permtail, sizeof(permtail)); }
    TextureInfo() {}
    ~TextureInfo() throw() {}
};

struct TextureInterface {
    void** vtable;
};

struct TextureData {
    TextureInterface* interface;
    ~TextureData() throw() {}
};

struct NiTexture {
    uint8_t pad0[0x38];
    TextureData* textureData;
    __forceinline TextureData* GetTextureData() const { return textureData; }
    __forceinline NiTexture& operator=(const NiTexture& rhs_) { textureData = rhs_.textureData; memcpy(pad0, rhs_.pad0, sizeof(pad0)); return *this; }
};

typedef void (*GetDescFunction)(TextureInterface*, TextureInfo*);

bool FUN_141d0f800(void* self, NiTexture* texture)
{
    __declspec(align(8)) TextureData* __restrict data;
    data = texture ? texture->GetTextureData() : nullptr;
    if (data && (&data->interface)[0]) {
        __declspec(align(16)) TextureInfo info;
        ((GetDescFunction)data->interface->vtable[8])((&data->interface)[0], &info);
        return info.dimension == 9;
    }
    return false;
}
