/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "pss.h"

struct callback {
    const char *msg;
    const char *a;
    const char *b;
    void (*c)();
};

void callAvrcpConnectCb() __asm__("FUN_081cf880");
void callAvrcpAcceptCb() __asm__("FUN_081cf64c");
void callAvrcpRejectCb() __asm__("FUN_081cf438");
void callAvrcpDisconnectCb() __asm__("FUN_081cf2c8");
void callAvrcpSendKeyCb() __asm__("FUN_081cf0e0");
void callAvrcpGetSupportedCompanies() __asm__("FUN_081cef30");
void callAvrcpGetSupportedEvents() __asm__("FUN_081ced80");
void callAvrcpListPlayerSettingAttributes() __asm__("FUN_081cebfc");
void callAvrcpListPlayerSettingValues() __asm__("FUN_081cea2c");
void callAvrcpGetPlayerSettingValues() __asm__("FUN_081ce7ec");
void callAvrcpSetPlayerSettingValues() __asm__("FUN_081ce4d8");
void callAvrcpGetMdaMediaInfo() __asm__("FUN_081ce24c");
void callAvrcpGetPlayStatus() __asm__("FUN_081ce09c");
void callAvrcpInformBatteryStatus() __asm__("FUN_081cdee0");
void callAvrcpInformCharacterSet() __asm__("FUN_081cdb64");
void callAvrcpSetEventDestinationCb() __asm__("FUN_081cd960");

struct callback avrcp_callbacks[] __asm__("d_083b6370") = {
    { "BSS_AVRCP_Connect", "addr:STRING, localChannelRole:[CONTROLLER,TARGET]",
        "handle:INT, result:[BSS_AVRCP_OK, BSS_AVRCP_ERROR], reason:STRING", callAvrcpConnectCb },
    { "BSS_AVRCP_Accept", "addr:STRING, localChannelRole:[CONTROLLER,TARGET]",
        "handle:INT, result:[BSS_AVRCP_OK, BSS_AVRCP_ERROR], reason:STRING", callAvrcpAcceptCb },
    { "BSS_AVRCP_Reject", "addr:STRING, localChannelRole:[CONTROLLER,TARGET]",
        "result:[BSS_AVRCP_OK, BSS_AVRCP_ERROR], reason:STRING", callAvrcpRejectCb },
    { "BSS_AVRCP_Disconnect", "handle:INT", "result:[BSS_AVRCP_OK, BSS_AVRCP_ERROR], reason:STRING",
        callAvrcpDisconnectCb },
    { "BSS_AVRCP_SendKeyCmd",
        "handle:INT, key:[BSS_AVRCP_KEY_0,BSS_AVRCP_KEY_1,BSS_AVRCP_KEY_2,BSS_AVRCP_KEY_3,BSS_AVRCP_KEY_4,BSS_AVRCP_KEY_5,BSS_AVRCP_KEY_6,BSS_AVRCP_KEY_7,BSS_AVRCP_KEY_8,BSS_AVRCP_KEY_9,BSS_AVRCP_KEY_DOT,BSS_AVRCP_KEY_ENTER,BSS_AVRCP_KEY_CLEAR,BSS_AVRCP_KEY_SOUND_SELECT,BSS_AVRCP_KEY_INPUT_SELECT,BSS_AVRCP_KEY_DISPLAY_INFORMATION,BSS_AVRCP_KEY_HELP,BSS_AVRCP_KEY_POWER,BSS_AVRCP_KEY_PLAY,BSS_AVRCP_KEY_STOP,BSS_AVRCP_KEY_PAUSE,BSS_AVRCP_KEY_RECORD,BSS_AVRCP_KEY_REWIND,BSS_AVRCP_KEY_FAST_FORWARD,BSS_AVRCP_KEY_EJECT,BSS_AVRCP_KEY_FORWARD,BSS_AVRCP_KEY_BACKWARD,BSS_AVRCP_KEY_ANGLE,BSS_AVRCP_KEY_SUBPICTURE,BSS_AVRCP_KEY_F1,BSS_AVRCP_KEY_F2,BSS_AVRCP_KEY_F3,BSS_AVRCP_KEY_F4,BSS_AVRCP_KEY_F5,BSS_AVRCP_KEY_NEXT_GROUP,BSS_AVRCP_KEY_PREV_GROUP,BSS_AVRCP_KEY_SELECT,BSS_AVRCP_KEY_UP,BSS_AVRCP_KEY_DOWN,BSS_AVRCP_KEY_LEFT,BSS_AVRCP_KEY_RIGHT,BSS_AVRCP_KEY_RIGHT_UP,BSS_AVRCP_KEY_RIGHT_DOWN,BSS_AVRCP_KEY_LEFT_UP,BSS_AVRCP_KEY_LEFT_DOWN,BSS_AVRCP_KEY_ROOT_MENU,BSS_AVRCP_KEY_SETUP_MENU,BSS_AVRCP_KEY_CONTENTS_MENU,BSS_AVRCP_KEY_FAVORITE_MENU,BSS_AVRCP_KEY_EXIT,BSS_AVRCP_KEY_CHANNEL_UP,BSS_AVRCP_KEY_CHANNEL_DOWN,BSS_AVRCP_KEY_PREVIOUS_CHANNEL,BSS_AVRCP_KEY_PAGE_UP,BSS_AVRCP_KEY_PAGE_DOWN,BSS_AVRCP_KEY_VOLUME_UP,BSS_AVRCP_KEY_VOLUME_DOWN,BSS_AVRCP_KEY_MUTE], action:[PRESS,RELEASE,PRESS_RELEASE]",
        "result:[BSS_AVRCP_OK, BSS_AVRCP_ERROR], reason:STRING", callAvrcpSendKeyCb },
    { "BSS_AVRCP_GetSupportedCompanies", "handle:INT",
        "result:[BSS_AVRCP_OK, BSS_AVRCP_ERROR], reason:STRING, companyIdList: LIST (1) OF INT",
        callAvrcpGetSupportedCompanies },
    { "BSS_AVRCP_GetSupportedEvents", "handle:INT",
        "result:[BSS_AVRCP_OK, BSS_AVRCP_ERROR], reason:STRING, eventIdList: LIST (1) OF [BSS_AVRCP_PLAY_STATUS_CHANGED, BSS_AVRCP_TRACK_CHANGED, BSS_AVRCP_TRACK_REACHED_END, BSS_AVRCP_TRACK_REACHED_START, BSS_AVRCP_PLAY_POS_CHANGED, BSS_AVRCP_BATT_STATUS_CHANGED, BSS_AVRCP_SYSTEM_STATUS_CHANGED, BSS_AVRCP_PLAYER_SETTING_CHANGED]",
        callAvrcpGetSupportedEvents },
    { "BSS_AVRCP_ListPlayerSettingAttributes", "handle:INT",
        "result:[BSS_AVRCP_OK, BSS_AVRCP_ERROR], reason:STRING, playerAttribIdList: LIST (1) OF INT, playerAttribTextList: LIST (1) OF STRING, charSetList: LIST (1) OF INT",
        callAvrcpListPlayerSettingAttributes },
    { "BSS_AVRCP_ListPlayerSettingValues", "handle:INT, playerAttribId:INT",
        "result:[BSS_AVRCP_OK, BSS_AVRCP_ERROR], reason:STRING, playerValueIdList: LIST (1) OF INT, playerValueTextList: LIST (1) OF STRING, charSetList: LIST (1) OF INT",
        callAvrcpListPlayerSettingValues },
    { "BSS_AVRCP_GetPlayerSettingValues", "handle:INT, playerAttribIdList: LIST (1) OF INT",
        "result:[BSS_AVRCP_OK, BSS_AVRCP_ERROR], reason:STRING, playerAttribIdList: LIST (1) OF INT, playerValueIdList: LIST (1) OF INT",
        callAvrcpGetPlayerSettingValues },
    { "BSS_AVRCP_SetPlayerSettingValues",
        "handle:INT, playerAttribIdList: LIST (1) OF INT, playerValueIdList: LIST (1) OF INT",
        "result:[BSS_AVRCP_OK, BSS_AVRCP_ERROR], reason:STRING", callAvrcpSetPlayerSettingValues },
    { "BSS_AVRCP_GetMediaInfo",
        "handle:INT, mediaAttribIdList: LIST OF [BSS_AVRCP_MEDIA_ATTR_TITLE,\tBSS_AVRCP_MEDIA_ATTR_ARTIST, BSS_AVRCP_MEDIA_ATTR_ALBUM,\tBSS_AVRCP_MEDIA_ATTR_TRACK,\tBSS_AVRCP_MEDIA_ATTR_NUM_TRACKS, BSS_AVRCP_MEDIA_ATTR_GENRE,\tBSS_AVRCP_MEDIA_ATTR_DURATION]",
        "result:[BSS_AVRCP_OK, BSS_AVRCP_ERROR], reason:STRING, mediaAttribIdList: LIST OF [BSS_AVRCP_MEDIA_ATTR_TITLE,\tBSS_AVRCP_MEDIA_ATTR_ARTIST, BSS_AVRCP_MEDIA_ATTR_ALBUM,\tBSS_AVRCP_MEDIA_ATTR_TRACK,\tBSS_AVRCP_MEDIA_ATTR_NUM_TRACKS, BSS_AVRCP_MEDIA_ATTR_GENRE,\tBSS_AVRCP_MEDIA_ATTR_DURATION], charSetList: LIST (1) OF INT, mediaValueList: LIST (1) OF STRING",
        callAvrcpGetMdaMediaInfo },
    { "BSS_AVRCP_GetPlayStatus", "handle:INT",
        "result:[BSS_AVRCP_OK, BSS_AVRCP_ERROR], reason:STRING, playStatus: LIST (1) OF [BSS_AVRCP_MEDIA_STOPPED, BSS_AVRCP_MEDIA_PLAYING, BSS_AVRCP_MEDIA_PAUSED, BSS_AVRCP_MEDIA_FWD_SEEK, BSS_AVRCP_MEDIA_REV_SEEK, BSS_AVRCP_MEDIA_ERROR], songLength:INT, songPosition:INT",
        callAvrcpGetPlayStatus },
    { "BSS_AVRCP_InformBatteryStatus",
        "handle:INT, batteryStatus:[BSS_AVRCP_BATT_STATUS_NORMAL, BSS_AVRCP_BATT_STATUS_WARNING, BSS_AVRCP_BATT_STATUS_CRITICAL, BSS_AVRCP_BATT_STATUS_EXTERNAL, BSS_AVRCP_BATT_STATUS_FULL_CHARGE]",
        "result:[BSS_AVRCP_OK, BSS_AVRCP_ERROR], reason:STRING", callAvrcpInformBatteryStatus },
    { "BSS_AVRCP_InformCharacterSet", "handle:INT, charSetList: LIST (1) OF INT",
        "result:[BSS_AVRCP_OK, BSS_AVRCP_ERROR], reason:STRING", callAvrcpInformCharacterSet },
    { "BSS_AVRCP_SetEventDestination", "handle:INT, destination:STRING",
        "result:[BSS_AVRCP_OK, BSS_AVRCP_ERROR], reason:STRING", callAvrcpSetEventDestinationCb },
    { 0 },
};

static inline int registerCallbacks(struct avrcp *self)
{
    int fail = 0;
    int i;

    for (i = 0; avrcp_callbacks[i].msg != 0 && fail == 0; i++) {
        if (CDispatcher_AddCallMsgListener(self->owner, *self->dispatcher, avrcp_callbacks[i].msg, avrcp_callbacks[i].a,
                                           avrcp_callbacks[i].b, avrcp_callbacks[i].c, self) != 0) {
            CDispatcher_SendError2Router(self->owner, "registerCallbacks(): CDispatcher_AddCallMsgListener() failed.");
            fail = 1;
        }
    }
    return fail;
}

int AVRCP_GcfInit(struct avrcp **out, void *owner, void *config, void **dispatcher) __asm__("FUN_081cd324");
int a2dp_absvol_gcfInit(struct avrcp *self);
void avctp_idleInit(void);

int AVRCP_GcfInit(struct avrcp **out, void *owner, void *config, void **dispatcher)
{
    int ret = 0;
    struct avrcp *self;
    void *io;
    int i;

    if (out == 0 || owner == 0 || config == 0 || dispatcher == 0)
        return 1;
    self = internStarRec_PAL_calloc(1, sizeof(struct avrcp));
    if (self == 0) {
        CDispatcher_SendError2Router(owner, "AVRCP_GcfInit()(): StarRec_PAL_calloc( t_AvrcpComponent ) failed.");
        ret = 1;
        goto done;
    }
    self->dispatcher = dispatcher;
    self->owner = owner;
    self->config = config;
    if (ConfigMgr_GetValueIntegerElemDef(config, "BSS_AVRCP", "MaxControllerConnections", 0, 0, 4, 0,
                                         &self->max_controllers) != 0) {
        CDispatcher_SendError2Router(owner, "AVRCP_GcfInit()(): configMgrGetValueIntegerElemDef() failed.");
        internStarRec_PAL_free(self);
        *out = 0;
        ret = 1;
        goto done;
    }
    if (ConfigMgr_GetValueIntegerElemDef(config, "BSS_AVRCP", "MaxTargetConnections", 0, 0, 4, 0,
                                         &self->max_targets) != 0) {
        CDispatcher_SendError2Router(owner, "AVRCP_GcfInit()(): configMgrGetValueIntegerElemDef() failed.");
        internStarRec_PAL_free(self);
        *out = 0;
        ret = 1;
        goto done;
    }
    if (self->max_controllers + self->max_targets <= 0) {
        *out = self;
        goto done;
    }
    io = _io_open("/dev/bt/avrcpconf/", config);
    if (io == 0)
        avrcp_SendError(self, "AVRCP_GcfInit()(): _io_open() failed.");
    else
        _io_close(io);
    self->stream_count = self->max_controllers + self->max_targets;
    self->instance = internStarRec_PAL_calloc(1, sizeof(struct avrcp_instance));
    if (self->instance == 0) {
        CDispatcher_SendError2Router(owner, "AVRCP_GcfInit()(): StarRec_PAL_calloc( t_AvrcpInstance ) failed.");
        internStarRec_PAL_free(self);
        self = 0;
        *out = self;
        ret = 1;
        goto done;
    }
    self->instance->self = self;
    self->instance->list = 0;
    self->instance->active = 0;
    if (StarRec_LL_init(&self->instance->list) != 0) {
        ret = 1;
        goto done;
    }
    self->streams = internStarRec_PAL_calloc(self->stream_count, sizeof(struct avrcp_stream));
    if (self->streams == 0) {
        CDispatcher_SendError2Router(owner, "AVRCP_GcfInit()(): StarRec_PAL_calloc( t_AvrcpInstance ) failed.");
        internStarRec_PAL_free(self);
        self = 0;
        *out = self;
        ret = 1;
        goto done;
    }
    for (i = 0; i < self->stream_count; i++)
        self->streams[i].pending = 0;
    for (i = 0; i < self->stream_count; i++) {
        self->streams[i].id = i + 1;
        self->streams[i].owner = (void **)self;
        self->streams[i].dest = 0;
        self->streams[i].connected = 0;
        if (StarRec_LL_init(&self->streams[i].pending) != 0) {
            ret = 1;
            break;
        }
    }
    if (ret) {
        for (i = 0; i < self->stream_count; i++) {
            StarRec_LL_deInit(&self->streams[i].pending);
            self->streams[i].pending = 0;
        }
        internStarRec_PAL_free(self->streams);
        self->streams = 0;
        internStarRec_PAL_free(self);
        self = 0;
        *out = self;
        goto done;
    }
    if (registerCallbacks(self) != 0) {
        CDispatcher_SendError2Router(owner, "AVRCP_GcfInit(): registerCallbacks() failed.");
        for (i = 0; i < self->stream_count; i++) {
            StarRec_LL_deInit(&self->streams[i].pending);
            self->streams[i].pending = 0;
        }
        internStarRec_PAL_free(self->streams);
        self->streams = 0;
        internStarRec_PAL_free(self);
        ret = 1;
        goto done;
    }
    a2dp_absvol_gcfInit(self);
    avctp_idleInit();
    *out = self;
done:
    return ret;
}
