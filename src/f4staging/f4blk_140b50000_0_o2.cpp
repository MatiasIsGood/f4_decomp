// src/f4staging/f4blk_140b50000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140b50550
namespace f4m_140b50550 {
struct Movie;
struct MovieValue;
struct ObjectInterface { void* methods; Movie* movie; };
bool FUN_1420a8060(ObjectInterface*, void*, const char*, MovieValue*, bool);
bool FUN_1420d05e0(ObjectInterface*, void*, const char*, const MovieValue*, bool);
void FUN_1420b9c80(ObjectInterface*, MovieValue*, void*);
uint32_t FUN_1420a1e60(ObjectInterface*, void*);
bool FUN_1420a5b50(ObjectInterface*, void*, uint32_t, MovieValue*);
void FUN_1412c1230(Movie*, MovieValue*, const char*);
void FUN_140b50290(MovieValue* item);

struct MovieValue {
    ObjectInterface* objectInterface;
    enum ValueType { Undefined, Boolean = 2, UInt = 4, Number = 5, DisplayObject = 10, Mask = 0x8f };
    ValueType type;
    union {
        bool boolean;
        uint32_t integer;
        double number;
        const char* string;
        const char** managedString;
        void* object;
    } data;
    void* movieState;

    MovieValue() : objectInterface(0), type(Undefined) {}
    explicit MovieValue(bool value) : objectInterface(0), type(Boolean) { data.boolean = value; }
    explicit MovieValue(uint32_t value) : objectInterface(0), type(UInt) { data.integer = value; }
    bool IsManaged() const { return (static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0; }
    ValueType Type() const { return static_cast<ValueType>(type & Mask); }
    const char* String() const { return IsManaged() ? *data.managedString : data.string; }
    bool Get(const char* member, MovieValue& result) const {
        return FUN_1420a8060(objectInterface, data.object, member, &result, (type & Mask) == DisplayObject);
    }
    void Set(const char* member, MovieValue& value) {
        FUN_1420d05e0(objectInterface, data.object, member, &value, Type() == DisplayObject);
    }
    void Release() {
        if (IsManaged()) FUN_1420b9c80(objectInterface, this, data.object);
    }
    void Clear() {
        if (IsManaged()) {
            FUN_1420b9c80(objectInterface, this, data.object);
            objectInterface = 0;
        }
        type = Undefined;
    }
    uint32_t Size() const { return FUN_1420a1e60(objectInterface, data.object); }
    void At(uint32_t index, MovieValue& value) const { FUN_1420a5b50(objectInterface, data.object, index, &value); }
};
extern MovieValue DAT_145a67660;
extern MovieValue DAT_145a67600;

void FUN_140b50550(MovieValue* bundle) {
    MovieValue ownerID, item, completed, version, localVersion, ids, contentID;
    {
        MovieValue zero(0u);
        bundle->Set("bundleDownloadsFinished", zero);
        zero.Release();
    }
    bundle->Get("bundleIDs", ids);
    for (uint32_t index = 0; index < ids.Size(); ++index) {
        ids.At(index, item);
        DAT_145a67660.Get(item.String(), item);
        {
            MovieValue owned(true);
            item.Set("owned", owned);
            owned.Release();
        }
        bundle->Get("contentId", contentID);
        FUN_1412c1230(DAT_145a67600.objectInterface->movie, &ownerID, contentID.String());
        item.Set("bundleDownloadOwnerID", ownerID);
        if (item.Get("localVersion", localVersion) && localVersion.Type() == MovieValue::Number &&
            item.Get("version", version) && version.Type() == MovieValue::Number &&
            static_cast<int32_t>(localVersion.data.number) == static_cast<int32_t>(version.data.number)) {
            bundle->Get("bundleDownloadsFinished", completed);
            MovieValue count(completed.data.integer + 1);
            bundle->Set("bundleDownloadsFinished", count);
            count.Release();
        } else {
            FUN_140b50290(&item);
        }
    }
    contentID.Clear();
    ids.Clear();
    localVersion.Clear();
    version.Clear();
    completed.Clear();
    item.Clear();
    ownerID.Clear();
}
}   // namespace f4m_140b50550
