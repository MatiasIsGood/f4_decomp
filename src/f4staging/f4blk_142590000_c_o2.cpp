// src/f4staging/f4blk_142590000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14259c010
namespace f4m_14259c010 {
struct ResultMapping {
    uint64_t serviceCode;
    uint32_t result;
};
struct ResultMap;
extern ResultMapping DAT_1465955c0[317];
extern uint32_t DAT_146596990;
extern bool DAT_146596994;
extern ResultMap DAT_1465969a0;

ResultMapping* FUN_1425a5d00(ResultMapping*, const uint64_t&, const uint32_t&);
ResultMapping* FUN_1425a4f60(ResultMapping*, const ResultMapping*, int);
void FUN_1425a6230(ResultMap*);
int FUN_142936bcc(void (*)());
void DAT_142c043c0();
void FUN_1425a6c50(ResultMap*, const uint64_t*, const uint32_t*);
void FUN_1425a6630(ResultMap*, const uint64_t*, uint32_t*);

static void InitializeMapping(ResultMapping& dest, uint64_t code, uint32_t value) {
    dest.serviceCode = code;
    dest.result = value;
}

uint32_t FUN_14259c010(uint64_t serviceCode) {
    uint32_t resultValue;
    uint32_t initialized = DAT_146596990;
    if (!(initialized & 1)) {
        DAT_146596990 = initialized |= 1;
        InitializeMapping(DAT_1465955c0[0], 0x0000000000000000ull, 0); // Success
        InitializeMapping(DAT_1465955c0[1], 0x0001000000000000ull, 4); // Unknown
        InitializeMapping(DAT_1465955c0[2], 0x0001000000000001ull, 6); // SystemInactive
        InitializeMapping(DAT_1465955c0[3], 0x0001000000000002ull, 3); // InvalidArgument
        InitializeMapping(DAT_1465955c0[4], 0x0003000000000000ull, 8); // InvalidURL
        InitializeMapping(DAT_1465955c0[5], 0x0003000000000001ull, 9); // UnrecognizedUrlScheme
        InitializeMapping(DAT_1465955c0[6], 0x0003000000000002ull, 10); // UnknownMethod
        InitializeMapping(DAT_1465955c0[7], 0x0003000000000004ull, 11); // AlreadyConnected
        InitializeMapping(DAT_1465955c0[8], 0x0003000000000005ull, 12); // CannotConnect
        InitializeMapping(DAT_1465955c0[9], 0x0003000000000006ull, 13); // Timeout
        InitializeMapping(DAT_1465955c0[10], 0x0003000000000007ull, 14); // DnsError
        InitializeMapping(DAT_1465955c0[11], 0x0003000000000008ull, 15); // Cancelled
        InitializeMapping(DAT_1465955c0[12], 0x0002000000000000ull, 16); // ClientError
        InitializeMapping(DAT_1465955c0[13], 0x0002000000000001ull, 17); // ServerError
        InitializeMapping(DAT_1465955c0[14], 0x0002000000000002ull, 18); // UnknownStatus
        InitializeMapping(DAT_1465955c0[15], 0x0002000000000003ull, 19); // UserExpired
        InitializeMapping(DAT_1465955c0[16], 0x0004000000000000ull, 109); // BeamOtpRequired
        InitializeMapping(DAT_1465955c0[17], 0x0004000000000001ull, 110); // BeamLegalDocumentAcceptanceRequired
        InitializeMapping(DAT_1465955c0[18], 0x0004000000000002ull, 111); // BeamOutsideGracePeriod
        InitializeMapping(DAT_1465955c0[19], 0x0004000000000003ull, 130); // BeamBadRequest
        InitializeMapping(DAT_1465955c0[20], 0x0004000000000004ull, 131); // BeamInvalidJson
        InitializeMapping(DAT_1465955c0[21], 0x0004000000000005ull, 132); // BeamMissingJsonParameters
        InitializeMapping(DAT_1465955c0[22], 0x0004000000000006ull, 133); // BeamRequiredDataMissing
        InitializeMapping(DAT_1465955c0[23], 0x0004000000000007ull, 134); // BeamDataMismatch
        InitializeMapping(DAT_1465955c0[24], 0x0004000000000008ull, 135); // BeamApiCommunicationError
        InitializeMapping(DAT_1465955c0[25], 0x0004000000000009ull, 136); // BeamUnauthorized
        InitializeMapping(DAT_1465955c0[26], 0x000400000000000aull, 137); // BeamInvalidData
        InitializeMapping(DAT_1465955c0[27], 0x000400000000000bull, 138); // BeamInvalidAccessToken
        InitializeMapping(DAT_1465955c0[28], 0x000400000000000cull, 139); // BeamInvalidOrMissingAccessApiKey
        InitializeMapping(DAT_1465955c0[29], 0x000400000000000dull, 140); // BeamInvalidOrMissingServerApiKey
        InitializeMapping(DAT_1465955c0[30], 0x000400000000000eull, 141); // BeamInvalidServerApiKeyPermission
        InitializeMapping(DAT_1465955c0[31], 0x000400000000000full, 142); // BeamNoServerApiKeyPermission
        InitializeMapping(DAT_1465955c0[32], 0x0004000000000010ull, 143); // BeamInvalidServerApiKeyForRemoteAddress
        InitializeMapping(DAT_1465955c0[33], 0x0004000000000011ull, 115); // BeamAccountIsGloballyBanned
        InitializeMapping(DAT_1465955c0[34], 0x0004000000000012ull, 116); // BeamAccountIsBannedFromProduct
        InitializeMapping(DAT_1465955c0[35], 0x0004000000000013ull, 112); // BeamAccountIsNotCoppaCompliant
        InitializeMapping(DAT_1465955c0[36], 0x0004000000000014ull, 106); // BeamIncorrectPassword
        InitializeMapping(DAT_1465955c0[37], 0x0004000000000015ull, 117); // BeamAccountisBannedFromProductWithExpiration
        InitializeMapping(DAT_1465955c0[38], 0x0004000000000016ull, 106); // BeamInvalidCredentials
        InitializeMapping(DAT_1465955c0[39], 0x0004000000000017ull, 144); // BeamForbidden
        InitializeMapping(DAT_1465955c0[40], 0x0004000000000018ull, 118); // BeamDeviceBlocked
        InitializeMapping(DAT_1465955c0[41], 0x0004000000000019ull, 145); // BeamUnknownEndpoint
        InitializeMapping(DAT_1465955c0[42], 0x000400000000001aull, 107); // BeamObjectNotFound
        InitializeMapping(DAT_1465955c0[43], 0x000400000000001bull, 146); // BeamUnkownAccount
        InitializeMapping(DAT_1465955c0[44], 0x000400000000001cull, 147); // BeamMethodNotAllowed
        InitializeMapping(DAT_1465955c0[45], 0x000400000000001dull, 148); // BeamConflict
        InitializeMapping(DAT_1465955c0[46], 0x000400000000001eull, 149); // BeamObjectAlreadyExists
        InitializeMapping(DAT_1465955c0[47], 0x000400000000001full, 119); // BeamUsernameAlreadyTaken
        InitializeMapping(DAT_1465955c0[48], 0x0004000000000020ull, 120); // BeamEmailAddressAlreadyTaken
        InitializeMapping(DAT_1465955c0[49], 0x0004000000000021ull, 121); // BeamInvalidUsername
        InitializeMapping(DAT_1465955c0[50], 0x0004000000000022ull, 122); // BeamInvalidPassword
        InitializeMapping(DAT_1465955c0[51], 0x0004000000000023ull, 123); // BeamInvalidEmailAddress
        InitializeMapping(DAT_1465955c0[52], 0x0004000000000024ull, 124); // BeamInvalidLegalDocumentIds
        InitializeMapping(DAT_1465955c0[53], 0x0004000000000025ull, 125); // BeamInvalidCountry
        InitializeMapping(DAT_1465955c0[54], 0x0004000000000026ull, 126); // BeamInvalidCoppaCompliant
        InitializeMapping(DAT_1465955c0[55], 0x0004000000000027ull, 127); // BeamInvalidSecretAnswer1
        InitializeMapping(DAT_1465955c0[56], 0x0004000000000028ull, 128); // BeamInvalidSecretAnswer2
        InitializeMapping(DAT_1465955c0[57], 0x0004000000000029ull, 129); // BeamInvalidLanguage
        InitializeMapping(DAT_1465955c0[58], 0x000400000000002aull, 108); // BeamErrorVerifyingExternalAuthentication
        InitializeMapping(DAT_1465955c0[59], 0x000400000000002bull, 150); // BeamUnprocessableEntity
        InitializeMapping(DAT_1465955c0[60], 0x000400000000002cull, 151); // BeamInvalidObjectData
        InitializeMapping(DAT_1465955c0[61], 0x000400000000002dull, 152); // BeamTooManyRequests
        InitializeMapping(DAT_1465955c0[62], 0x000400000000002eull, 153); // BeamServerError
        InitializeMapping(DAT_1465955c0[63], 0x000400000000002full, 154); // BeamOperationalError
        InitializeMapping(DAT_1465955c0[64], 0x0005000000000000ull, 155); // UslMaintenance
        InitializeMapping(DAT_1465955c0[65], 0x0005000000000001ull, 156); // UslServiceDisabled
        InitializeMapping(DAT_1465955c0[66], 0x0005000000000002ull, 157); // UslParameterInvalidOrMissing
        InitializeMapping(DAT_1465955c0[67], 0x0005000000000003ull, 158); // UslProfanityOrInvalidHeaderOrParameter
        InitializeMapping(DAT_1465955c0[68], 0x0005000000000004ull, 159); // UslInvalidInputReceived
        InitializeMapping(DAT_1465955c0[69], 0x0005000000000005ull, 160); // UslSyntaxErrorInJson
        InitializeMapping(DAT_1465955c0[70], 0x0005000000000006ull, 161); // UslInvalidUrl
        InitializeMapping(DAT_1465955c0[71], 0x0005000000000007ull, 162); // UslServiceRateExceeded
        InitializeMapping(DAT_1465955c0[72], 0x0005000000000008ull, 163); // UslUserRateExceeded
        InitializeMapping(DAT_1465955c0[73], 0x0005000000000009ull, 164); // UslInternalOrCommunicationError
        InitializeMapping(DAT_1465955c0[74], 0x000500000000000full, 165); // UslInvalidCaptcha
        InitializeMapping(DAT_1465955c0[75], 0x0007000000000001ull, 166); // UgcInvalidToken
        InitializeMapping(DAT_1465955c0[76], 0x0007000000000002ull, 167); // UgcMaximumMediaReached
        InitializeMapping(DAT_1465955c0[77], 0x0007000000000003ull, 168); // UgcInsufficientDataProvidedToInitiateUpload
        InitializeMapping(DAT_1465955c0[78], 0x0007000000000004ull, 169); // UgcUploadAlreadyInProgressForContent
        InitializeMapping(DAT_1465955c0[79], 0x0007000000000005ull, 170); // UgcUploadNotStartedForContent
        InitializeMapping(DAT_1465955c0[80], 0x0007000000000006ull, 171); // UgcUploadedPartCountNotMatchExpectedCount
        InitializeMapping(DAT_1465955c0[81], 0x0007000000000007ull, 172); // UgcChecksumFailure
        InitializeMapping(DAT_1465955c0[82], 0x0007000000000008ull, 173); // UgcInvalidActionOnNonActiveUpload
        InitializeMapping(DAT_1465955c0[83], 0x0007000000000009ull, 174); // UgcValidationError
        InitializeMapping(DAT_1465955c0[84], 0x000700000000000aull, 175); // UgcModDataBackendUploadError
        InitializeMapping(DAT_1465955c0[85], 0x000700000000000bull, 176); // UgcImageOrMediaBackendUploadError
        InitializeMapping(DAT_1465955c0[86], 0x000700000000000cull, 177); // UgcFileReconstructionFailed
        InitializeMapping(DAT_1465955c0[87], 0x000700000000000dull, 178); // UgcRequestInvalid
        InitializeMapping(DAT_1465955c0[88], 0x000700000000000eull, 179); // UgcUserNotAllowedToAccessContent
        InitializeMapping(DAT_1465955c0[89], 0x000700000000000full, 180); // UgcContentNameIsNotUnique
        InitializeMapping(DAT_1465955c0[90], 0x0007000000000010ull, 181); // UgcUserNotAllowedToAccessUserInfo
        InitializeMapping(DAT_1465955c0[91], 0x0007000000000011ull, 182); // UgcContentDoesNotExist
        InitializeMapping(DAT_1465955c0[92], 0x0007000000000012ull, 183); // UgcUserDoesNotExist
        InitializeMapping(DAT_1465955c0[93], 0x0007000000000013ull, 184); // UgcContentOrSubscriptionDoesNotExist
        InitializeMapping(DAT_1465955c0[94], 0x0007000000000014ull, 185); // UgcUserAlreadySubscribedToContent
        InitializeMapping(DAT_1465955c0[95], 0x0007000000000015ull, 186); // UgcUserNotSubscribedToContent
        InitializeMapping(DAT_1465955c0[96], 0x0007000000000016ull, 187); // UgcUserNotAllowedToCreateContent
        InitializeMapping(DAT_1465955c0[97], 0x0007000000000017ull, 188); // UgcUsernameOrEmailAddressAlreadyInUse
        InitializeMapping(DAT_1465955c0[98], 0x0007000000000018ull, 189); // UgcAccountCreationNotAllowed
        InitializeMapping(DAT_1465955c0[99], 0x0007000000000019ull, 190); // UgcUserNotAllowedToCreateAccounts
        InitializeMapping(DAT_1465955c0[100], 0x000700000000001aull, 191); // UgcUserNotAllowedToManageSubscriptions
        InitializeMapping(DAT_1465955c0[101], 0x000700000000001bull, 192); // UgcSubscriptioAlreadyExistsOrMaxSubscriptionReached
        InitializeMapping(DAT_1465955c0[102], 0x000700000000001cull, 193); // UgcUserNotAllowedToManageProperties
        InitializeMapping(DAT_1465955c0[103], 0x000700000000001dull, 194); // UgcUserNotAllowedToGetNotifications
        InitializeMapping(DAT_1465955c0[104], 0x000700000000001eull, 195); // UgcInboxDoesNotExist
        InitializeMapping(DAT_1465955c0[105], 0x000700000000001full, 196); // UgcUserNotAllowedTomarkNotificationAsRead
        InitializeMapping(DAT_1465955c0[106], 0x0007000000000020ull, 197); // UgcNotificationDoesNotExist
        InitializeMapping(DAT_1465955c0[107], 0x0007000000000021ull, 198); // UgcAddReleaseNotesBadRequest
        InitializeMapping(DAT_1465955c0[108], 0x0007000000000022ull, 199); // UgcAddReleaseNotesUnauthorized
        InitializeMapping(DAT_1465955c0[109], 0x0007000000000023ull, 200); // UgcAddReleaseNotesNotFound
        InitializeMapping(DAT_1465955c0[110], 0x0007000000000024ull, 201); // UgcGetReleaseNotesBadRequest
        InitializeMapping(DAT_1465955c0[111], 0x0007000000000025ull, 202); // UgcGetReleaseNotesUnauthorized
        InitializeMapping(DAT_1465955c0[112], 0x0007000000000026ull, 203); // UgcGetReleaseNotesNotFound
        InitializeMapping(DAT_1465955c0[113], 0x0007000000000027ull, 204); // UgcMediaEditBadRequest
        InitializeMapping(DAT_1465955c0[114], 0x0007000000000028ull, 205); // UgcMediaEditUnauthorized
        InitializeMapping(DAT_1465955c0[115], 0x0007000000000029ull, 206); // UgcMediaEditNotFound
        InitializeMapping(DAT_1465955c0[116], 0x000700000000002aull, 207); // UgcFollowContentBadRequest
        InitializeMapping(DAT_1465955c0[117], 0x000700000000002bull, 208); // UgcFollowContentUnauthorized
        InitializeMapping(DAT_1465955c0[118], 0x000700000000002cull, 209); // UgcFollowContentNotFound
        InitializeMapping(DAT_1465955c0[119], 0x000700000000002dull, 210); // UgcUnfollowContentBadRequest
        InitializeMapping(DAT_1465955c0[120], 0x000700000000002eull, 211); // UgcUnfollowContentUnauthorized
        InitializeMapping(DAT_1465955c0[121], 0x000700000000002full, 212); // UgcUnfollowContentNotFound
        InitializeMapping(DAT_1465955c0[122], 0x0007000000000030ull, 213); // UgcListFollowedContentBadRequest
        InitializeMapping(DAT_1465955c0[123], 0x0007000000000031ull, 214); // UgcListFollowedContentUnauthorized
        InitializeMapping(DAT_1465955c0[124], 0x0007000000000032ull, 215); // UgcListFollowedContentNotFound
        InitializeMapping(DAT_1465955c0[125], 0x0007000000000033ull, 216); // UgcFollowAuthorBadRequest
        InitializeMapping(DAT_1465955c0[126], 0x0007000000000034ull, 217); // UgcFollowAuthorUnauthorized
        InitializeMapping(DAT_1465955c0[127], 0x0007000000000035ull, 218); // UgcFollowAuthorNotFound
        InitializeMapping(DAT_1465955c0[128], 0x0007000000000036ull, 219); // UgcUserAlreadyFollowingAuthor
        InitializeMapping(DAT_1465955c0[129], 0x0007000000000037ull, 220); // UgcUnfollowAuthorBadRequest
        InitializeMapping(DAT_1465955c0[130], 0x0007000000000038ull, 221); // UgcUnfollowAuthorUnauthorized
        InitializeMapping(DAT_1465955c0[131], 0x0007000000000039ull, 222); // UgcUnfollowAuthorNotFound
        InitializeMapping(DAT_1465955c0[132], 0x000700000000003aull, 223); // UgcUserNotFollowingAuthor
        InitializeMapping(DAT_1465955c0[133], 0x000700000000003bull, 224); // UgcListFollowedAuthorBadRequest
        InitializeMapping(DAT_1465955c0[134], 0x000700000000003cull, 225); // UgcListFollowedAuthorUnauthorized
        InitializeMapping(DAT_1465955c0[135], 0x000700000000003dull, 226); // UgcListFollowedAuthorNotFound
        InitializeMapping(DAT_1465955c0[136], 0x000700000000003eull, 227); // UgcRateContentBadRequest
        InitializeMapping(DAT_1465955c0[137], 0x000700000000003full, 228); // UgcRateContentUnauthorized
        InitializeMapping(DAT_1465955c0[138], 0x0007000000000040ull, 229); // UgcRateContentNotFound
        InitializeMapping(DAT_1465955c0[139], 0x0007000000000041ull, 230); // UgcGetRatingBadRequest
        InitializeMapping(DAT_1465955c0[140], 0x0007000000000042ull, 231); // UgcGetRatingUnauthorized
        InitializeMapping(DAT_1465955c0[141], 0x0007000000000043ull, 232); // UgcGetRatingNotFound
        InitializeMapping(DAT_1465955c0[142], 0x0007000000000044ull, 233); // UgcCreateNotificationBadRequest
        InitializeMapping(DAT_1465955c0[143], 0x0007000000000045ull, 234); // UgcCreateNotificationUnauthorized
        InitializeMapping(DAT_1465955c0[144], 0x0007000000000046ull, 235); // UgcCreateNotificationNotFound
        InitializeMapping(DAT_1465955c0[145], 0x0007000000000047ull, 236); // UgcGetNotificationsBadRequest
        InitializeMapping(DAT_1465955c0[146], 0x0007000000000048ull, 237); // UgcGetNotificationsUnauthorized
        InitializeMapping(DAT_1465955c0[147], 0x0007000000000049ull, 238); // UgcGetNotificationsNotFound
        InitializeMapping(DAT_1465955c0[148], 0x000700000000004aull, 239); // UgcReadNotificationBadRequest
        ResultMapping entry = {0x000700000000004bull, 240};
        FUN_1425a4f60(&DAT_1465955c0[149], &entry, 0);
        uint64_t serviceValue;
        const auto constructMapping = [&](size_t index, uint64_t code, uint32_t result) {
            resultValue = result;
            serviceValue = code;
            FUN_1425a4f60(&DAT_1465955c0[index], FUN_1425a5d00(&entry, serviceValue, resultValue), 0);
        };
        constructMapping(150, 0x000700000000004cull, 241);
        constructMapping(151, 0x000700000000004dull, 242);
        constructMapping(152, 0x000700000000004eull, 243);
        constructMapping(153, 0x000700000000004full, 244);
        constructMapping(154, 0x0007000000000050ull, 245);
        constructMapping(155, 0x0007000000000051ull, 246);
        constructMapping(156, 0x0007000000000052ull, 247);
        constructMapping(157, 0x0007000000000053ull, 248);
        constructMapping(158, 0x0007000000000054ull, 249);
        constructMapping(159, 0x0007000000000055ull, 250);
        constructMapping(160, 0x0007000000000056ull, 251);
        constructMapping(161, 0x0007000000000057ull, 252);
        constructMapping(162, 0x0007000000000058ull, 253);
        constructMapping(163, 0x0007000000000059ull, 254);
        constructMapping(164, 0x000700000000005aull, 255);
        constructMapping(165, 0x000700000000005bull, 256);
        constructMapping(166, 0x000700000000005cull, 257);
        constructMapping(167, 0x000700000000005dull, 258);
        constructMapping(168, 0x000700000000005eull, 259);
        constructMapping(169, 0x000700000000005full, 261);
        constructMapping(170, 0x0007000000000060ull, 260);
        constructMapping(171, 0x0007000000000061ull, 262);
        constructMapping(172, 0x0007000000000062ull, 263);
        constructMapping(173, 0x0007000000000063ull, 265);
        constructMapping(174, 0x0007000000000064ull, 266);
        constructMapping(175, 0x0007000000000065ull, 267);
        constructMapping(176, 0x0007000000000066ull, 264);
        constructMapping(177, 0x000c000000000000ull, 283);
        constructMapping(178, 0x000c000000000001ull, 284);
        constructMapping(179, 0x000c000000000002ull, 285);
        constructMapping(180, 0x000c000000000003ull, 286);
        constructMapping(181, 0x000c000000000004ull, 287);
        constructMapping(182, 0x000c000000000005ull, 288);
        constructMapping(183, 0x000c000000000006ull, 289);
        constructMapping(184, 0x000c000000000007ull, 290);
        constructMapping(185, 0x000c000000000008ull, 291);
        constructMapping(186, 0x000c000000000009ull, 292);
        constructMapping(187, 0x000f000000000000ull, 296);
        constructMapping(188, 0x000f000000000001ull, 297);
        constructMapping(189, 0x000f000000000002ull, 298);
        constructMapping(190, 0x000f000000000003ull, 299);
        constructMapping(191, 0x0010000000000000ull, 300);
        constructMapping(192, 0x0010000000000001ull, 301);
        constructMapping(193, 0x0011000000000000ull, 302);
        constructMapping(194, 0x0011000000000001ull, 303);
        constructMapping(195, 0x0011000000000002ull, 304);
        constructMapping(196, 0x0011000000000003ull, 305);
        constructMapping(197, 0x0011000000000004ull, 306);
        constructMapping(198, 0x0011000000000005ull, 307);
        constructMapping(199, 0x0011000000000006ull, 308);
        constructMapping(200, 0x0011000000000007ull, 309);
        constructMapping(201, 0x0012000000000000ull, 310);
        constructMapping(202, 0x0012000000000001ull, 311);
        constructMapping(203, 0x0012000000000002ull, 312);
        constructMapping(204, 0x0012000000000003ull, 313);
        constructMapping(205, 0x0012000000000004ull, 314);
        constructMapping(206, 0x0012000000000005ull, 315);
        constructMapping(207, 0x0012000000000006ull, 316);
        constructMapping(208, 0x0012000000000007ull, 317);
        constructMapping(209, 0x0012000000000008ull, 318);
        constructMapping(210, 0x0012000000000009ull, 319);
        constructMapping(211, 0x001200000000000aull, 320);
        constructMapping(212, 0x001200000000000bull, 321);
        constructMapping(213, 0x0007000000000067ull, 268);
        constructMapping(214, 0x0002000000000005ull, 269);
        constructMapping(215, 0x0002000000000006ull, 270);
        constructMapping(216, 0x0007000000000068ull, 271);
        constructMapping(217, 0x0007000000000069ull, 272);
        constructMapping(218, 0x0017000000000000ull, 275);
        constructMapping(219, 0x0017000000000002ull, 276);
        constructMapping(220, 0x0017000000000003ull, 277);
        constructMapping(221, 0x0017000000000004ull, 278);
        constructMapping(222, 0x0017000000000005ull, 279);
        constructMapping(223, 0x0017000000000006ull, 280);
        constructMapping(224, 0x0001000000000006ull, 1);
        constructMapping(225, 0x001e000000000000ull, 293);
        constructMapping(226, 0x0001000000000003ull, 322);
        constructMapping(227, 0x0001000000000004ull, 323);
        constructMapping(228, 0x0001000000000005ull, 324);
        constructMapping(229, 0x001a000000000000ull, 63);
        constructMapping(230, 0x001a000000000001ull, 64);
        constructMapping(231, 0x001a000000000002ull, 65);
        constructMapping(232, 0x001a000000000003ull, 66);
        constructMapping(233, 0x001a000000000004ull, 67);
        constructMapping(234, 0x001a000000000005ull, 68);
        constructMapping(235, 0x001b000000000000ull, 20);
        constructMapping(236, 0x001b000000000001ull, 21);
        constructMapping(237, 0x001b000000000002ull, 22);
        constructMapping(238, 0x001b000000000003ull, 23);
        constructMapping(239, 0x001b000000000004ull, 24);
        constructMapping(240, 0x001b000000000005ull, 25);
        constructMapping(241, 0x001b000000000006ull, 26);
        constructMapping(242, 0x001b000000000007ull, 27);
        constructMapping(243, 0x001b000000000008ull, 28);
        constructMapping(244, 0x001b000000000009ull, 29);
        constructMapping(245, 0x001b00000000000aull, 30);
        constructMapping(246, 0x001b00000000000bull, 31);
        constructMapping(247, 0x001b00000000000cull, 32);
        constructMapping(248, 0x001b00000000000dull, 33);
        constructMapping(249, 0x001b00000000000eull, 34);
        constructMapping(250, 0x001b00000000000full, 35);
        constructMapping(251, 0x001b000000000010ull, 36);
        constructMapping(252, 0x001b000000000011ull, 37);
        constructMapping(253, 0x001b000000000012ull, 38);
        constructMapping(254, 0x001b000000000013ull, 39);
        constructMapping(255, 0x001b000000000014ull, 40);
        constructMapping(256, 0x001b000000000015ull, 41);
        constructMapping(257, 0x001b000000000016ull, 42);
        constructMapping(258, 0x001b000000000017ull, 43);
        constructMapping(259, 0x001b000000000018ull, 44);
        constructMapping(260, 0x001b000000000019ull, 45);
        constructMapping(261, 0x001b00000000001aull, 46);
        constructMapping(262, 0x001b00000000001bull, 47);
        constructMapping(263, 0x001b00000000001cull, 48);
        constructMapping(264, 0x001b00000000001dull, 49);
        constructMapping(265, 0x001b00000000001eull, 50);
        constructMapping(266, 0x001b00000000001full, 51);
        constructMapping(267, 0x001b000000000020ull, 52);
        constructMapping(268, 0x001b000000000021ull, 53);
        constructMapping(269, 0x001b000000000022ull, 54);
        constructMapping(270, 0x001b000000000023ull, 55);
        constructMapping(271, 0x001b000000000024ull, 56);
        constructMapping(272, 0x001b000000000025ull, 57);
        constructMapping(273, 0x001b000000000026ull, 58);
        constructMapping(274, 0x001b000000000027ull, 59);
        constructMapping(275, 0x001b000000000028ull, 60);
        constructMapping(276, 0x001b000000000029ull, 61);
        constructMapping(277, 0x001b00000000002aull, 62);
        constructMapping(278, 0x001e000000000001ull, 294);
        constructMapping(279, 0x001e000000000002ull, 295);
        constructMapping(280, 0x001f000000000001ull, 69);
        constructMapping(281, 0x001f000000000002ull, 70);
        constructMapping(282, 0x001f000000000003ull, 71);
        constructMapping(283, 0x001f000000000004ull, 72);
        constructMapping(284, 0x001f000000000007ull, 73);
        constructMapping(285, 0x001f000000000008ull, 74);
        constructMapping(286, 0x001f000000000009ull, 75);
        constructMapping(287, 0x001f00000000000aull, 76);
        constructMapping(288, 0x001f00000000000bull, 77);
        constructMapping(289, 0x001f00000000000cull, 78);
        constructMapping(290, 0x001f00000000000dull, 79);
        constructMapping(291, 0x001f00000000000eull, 80);
        constructMapping(292, 0x001f00000000000full, 81);
        constructMapping(293, 0x001f000000000010ull, 82);
        constructMapping(294, 0x001f000000000012ull, 83);
        constructMapping(295, 0x001f000000000013ull, 84);
        constructMapping(296, 0x001f000000000014ull, 85);
        constructMapping(297, 0x0021000000000009ull, 86);
        constructMapping(298, 0x002100000000000aull, 87);
        constructMapping(299, 0x002100000000000cull, 88);
        constructMapping(300, 0x002100000000001cull, 89);
        constructMapping(301, 0x002100000000001dull, 90);
        constructMapping(302, 0x002100000000002full, 91);
        constructMapping(303, 0x0021000000000030ull, 92);
        constructMapping(304, 0x0021000000000031ull, 93);
        constructMapping(305, 0x0021000000000032ull, 94);
        constructMapping(306, 0x0021000000000033ull, 95);
        constructMapping(307, 0x0021000000000034ull, 96);
        constructMapping(308, 0x0021000000000035ull, 97);
        constructMapping(309, 0x0021000000000036ull, 98);
        constructMapping(310, 0x0021000000000037ull, 99);
        constructMapping(311, 0x0021000000000038ull, 100);
        constructMapping(312, 0x0021000000000039ull, 101);
        constructMapping(313, 0x002100000000003aull, 102);
        constructMapping(314, 0x002100000000003bull, 103);
        constructMapping(315, 0x002100000000003cull, 104);
        constructMapping(316, 0x002100000000003dull, 105);
    }
    if (!(initialized & 2)) {
        DAT_146596990 = initialized | 2;
        FUN_1425a6230(&DAT_1465969a0);
        FUN_142936bcc(DAT_142c043c0);
    }
    if (!DAT_146596994) {
        DAT_146596994 = true;
        for (size_t index = 0; index < 317; ++index) {
            const ResultMapping &entry = DAT_1465955c0[index];
            FUN_1425a6c50(&DAT_1465969a0, &entry.serviceCode, &entry.result);
        }
    }
    resultValue = 4;
    FUN_1425a6630(&DAT_1465969a0, &serviceCode, &resultValue);
    return resultValue;
}
}   // namespace f4m_14259c010
