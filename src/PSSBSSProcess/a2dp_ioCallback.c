/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "pss.h"

struct a2dp_iostream {
    struct a2dp *self;
    int id;
    int active;
    void *io;
    const char *dest;
    void *pending;
};

struct a2dp_ioev {
    unsigned char type;
    unsigned char status;
    unsigned char reason;
    char pad3;
    int key;
    union {
        char *str;
        unsigned char *pb;
        int i;
    } f8;
    union {
        char *str;
        unsigned char *pb;
        int i;
    } f12;
    union {
        char *str;
        unsigned short h;
    } f16;
    union {
        int i;
        unsigned short h;
    } f20;
    int f24;
    unsigned short h28;
    short pad30;
    unsigned short h32;
};

int StarRec_LL_search(void *list, void *item, int key, int (*cmp)(int, int)) __asm__("StarRec_LL_search");
int StarRec_LL_remove(void *list, int key) __asm__("StarRec_LL_remove");
int avrcp_differ(int a, int b) __asm__("FUN_081cd2e8");
const char *a2dp_coding_name(int decoded) __asm__("FUN_081cca90");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("StarRec_PAL_strcat");
int GCFStruct_CreateEvnt(const char *dest, const char *name, void **evt) __asm__("GCFStruct_CreateEvnt");

void a2dp_dbg_conn(const char *tag, int a, int b, int c);
void a2dp_ioCallback(struct a2dp_ioev *ev, struct a2dp_iostream *s) __asm__("FUN_081ccab0");

static __inline__ const char *a2dp_resultStr(unsigned char r)
{
    const char *s;

    switch (r) {
    case 0:
        s = "BSS_A2DP_OK";
        break;
    case 1:
        s = "BSS_A2DP_ERROR";
        break;
    default:
        s = "BSS_A2DP_ERROR";
        break;
    }
    return s;
}

static __inline__ const char *a2dp_reasonStr(unsigned char r)
{
    const char *s;

    switch (r) {
    case 0:
        s = "BSS_A2DP_REASON_ADDRESS_ERROR";
        break;
    case 1:
        s = "BSS_A2DP_REASON_ALREADY_DEFINED";
        break;
    case 2:
        s = "BSS_A2DP_REASON_AUDIO_CONF_INVALID";
        break;
    case 3:
        s = "BSS_A2DP_REASON_IN_USE";
        break;
    case 4:
        s = "BSS_A2DP_REASON_INVALID_ALLOCATION_METHOD";
        break;
    case 5:
        s = "BSS_A2DP_REASON_INVALID_BIT_RATE";
        break;
    case 6:
        s = "BSS_A2DP_REASON_INVALID_BLOCK_LENGTH";
        break;
    case 7:
        s = "BSS_A2DP_REASON_INVALID_CHANNEL_MODE";
        break;
    case 8:
        s = "BSS_A2DP_REASON_INVALID_CHANNELS";
        break;
    case 9:
        s = "BSS_A2DP_REASON_INVALID_CODEC_TYPE";
        break;
    case 10:
        s = "BSS_A2DP_REASON_INVALID_CP_FORMAT";
        break;
    case 11:
        s = "BSS_A2DP_REASON_INVALID_CP_TYPE";
        break;
    case 12:
        s = "BSS_A2DP_REASON_INVALID_HANDLE";
        break;
    case 13:
        s = "BSS_A2DP_REASON_INVALID_LAYER";
        break;
    case 14:
        s = "BSS_A2DP_REASON_INVALID_OBJECT_TYPE";
        break;
    case 15:
        s = "BSS_A2DP_REASON_INVALID_MAX_BITPOOL_VALUE";
        break;
    case 16:
        s = "BSS_A2DP_REASON_INVALID_MIN_BITPOOL_VALUE";
        break;
    case 17:
        s = "BSS_A2DP_REASON_INVALID_SAMPLING_FREQUENCY";
        break;
    case 18:
        s = "BSS_A2DP_REASON_INVALID_SUBBANDS";
        break;
    case 19:
        s = "BSS_A2DP_REASON_INVALID_VERSION";
        break;
    case 20:
        s = "BSS_A2DP_REASON_NO_INCOMING_CONNECTION";
        break;
    case 21:
        s = "BSS_A2DP_REASON_NO_RESOURCES";
        break;
    case 22:
        s = "BSS_A2DP_REASON_NOT_REGISTERED";
        break;
    case 23:
        s = "BSS_A2DP_REASON_NOT_SUPPORTED_ALLOCATION_METHOD";
        break;
    case 24:
        s = "BSS_A2DP_REASON_NOT_SUPPORTED_BIT_RATE";
        break;
    case 25:
        s = "BSS_A2DP_REASON_NOT_SUPPORTED_CHANNEL_MODE";
        break;
    case 26:
        s = "BSS_A2DP_REASON_NOT_SUPPORTED_CHANNELS";
        break;
    case 27:
        s = "BSS_A2DP_REASON_NOT_SUPPORTED_STREAM_ROLE";
        break;
    case 28:
        s = "BSS_A2DP_REASON_NOT_SUPPORTED_CODEC_TYPE";
        break;
    case 29:
        s = "BSS_A2DP_REASON_NOT_SUPPORTED_CRC";
        break;
    case 30:
        s = "BSS_A2DP_REASON_NOT_SUPPORTED_LAYER";
        break;
    case 31:
        s = "BSS_A2DP_REASON_NOT_SUPPORTED_MAX_BITPOOL_VALUE";
        break;
    case 32:
        s = "BSS_A2DP_REASON_NOT_SUPPORTED_MAXIMUM_SUL";
        break;
    case 33:
        s = "BSS_A2DP_REASON_NOT_SUPPORTED_MIN_BITPOOL_VALUE";
        break;
    case 34:
        s = "BSS_A2DP_REASON_NOT_SUPPORTED_MPF";
        break;
    case 35:
        s = "BSS_A2DP_REASON_NOT_SUPPORTED_OBJECT_TYPE";
        break;
    case 36:
        s = "BSS_A2DP_REASON_NOT_SUPPORTED_SAMPLING_FREQUENCY";
        break;
    case 37:
        s = "BSS_A2DP_REASON_NOT_SUPPORTED_SUBBANDS";
        break;
    case 38:
        s = "BSS_A2DP_REASON_NOT_SUPPORTED_VBR";
        break;
    case 39:
        s = "BSS_A2DP_REASON_NOT_SUPPORTED_VERSION";
        break;
    case 40:
        s = "BSS_A2DP_REASON_MAX_CONNECTIONS_NOT_DEFINED";
        break;
    case 41:
        s = "BSS_A2DP_REASON_WRONG_STATE";
        break;
    case 48:
        s = "BSS_A2DP_REASON_AUDIO_DEVICE_NOT_OPEN";
        break;
    case 49:
        s = "BSS_A2DP_REASON_AUDIO_ERROR";
        break;
    case 254:
        s = "BSS_A2DP_REASON_UNKNOWN";
        break;
    case 255:
        s = "";
        break;
    default:
        s = "BSS_A2DP_REASON_DEFAULT";
        break;
    }
    return s;
}

void a2dp_ioCallback(struct a2dp_ioev *ev, struct a2dp_iostream *s)
{
    char *cp = 0;
    struct a2dp *self = 0;
    void *resp = 0;
    char *feature = 0;
    char *features = 0;
    const char *output;
    int key;

    a2dp_dbg_conn("iocb", ev->type, ev->status, s ? s->active : -1);
    if (s == 0 || (self = s->self) == 0 || s->active == 0)
        return;
    if ((key = ev->key) != 0) {
        if (StarRec_LL_search(s->pending, &resp, key, avrcp_differ) != 0)
            resp = 0;
        StarRec_LL_remove(s->pending, key);
    }
    switch (ev->type) {
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
        if (GCFStruct_AppendIdentFV(resp, "result", a2dp_resultStr(ev->status)) != 0)
            a2dp_SendError(self, "a2dpGcfCallback(): error when appending result.");
        if (GCFStruct_AppendStringFV(resp, "reason", a2dp_reasonStr(ev->reason)) != 0)
            a2dp_SendError(self, "a2dpGcfCallback(): error when appending reason.");
        break;
    case 48:
        if (ev->status == 0) {
            feature = ev->f8.str;
            if (GCFStruct_CreateEvnt(s->dest, "BSS_A2DP_REOPEN_REQUEST", &resp) != 0)
                resp = 0;
            else if (GCFStruct_AppendIntFV(resp, "handle", s->id) != 0)
                a2dp_SendError(self, "a2dpGcfCallback(): error when appending handle.");
            else if (GCFStruct_AppendIntFV(resp, "type", *ev->f12.pb) != 0)
                a2dp_SendError(self, "a2dpGcfCallback(): error when appending type.");
            else if (GCFStruct_AppendStringFV(resp, "feature", feature) != 0)
                a2dp_SendError(self, "a2dpGcfCallback(): error when appending feature.");
        }
        break;
    case 49:
        if (GCFStruct_CreateEvnt(s->dest, "BSS_A2DP_START_REQUEST", &resp) != 0)
            resp = 0;
        else if (GCFStruct_AppendIntFV(resp, "handle", s->id) != 0)
            a2dp_SendError(self, "a2dpGcfCallback(): error when appending handle.");
        break;
    case 50:
        if (GCFStruct_CreateEvnt(s->dest, "BSS_A2DP_IDLED", &resp) != 0)
            resp = 0;
        else if (GCFStruct_AppendIntFV(resp, "handle", s->id) != 0)
            a2dp_SendError(self, "a2dpGcfCallback(): error when appending handle.");
        break;
    case 51:
        if (GCFStruct_CreateEvnt(s->dest, "BSS_A2DP_SUSPENDED", &resp) != 0)
            resp = 0;
        else if (GCFStruct_AppendIntFV(resp, "handle", s->id) != 0)
            a2dp_SendError(self, "a2dpGcfCallback(): error when appending handle.");
        break;
    case 52:
        if (GCFStruct_CreateEvnt(s->dest, "BSS_A2DP_RECONFIGURE_REQUEST", &resp) != 0)
            resp = 0;
        else if (GCFStruct_AppendIntFV(resp, "handle", s->id) != 0)
            a2dp_SendError(self, "a2dpGcfCallback(): error when appending handle.");
        else if (GCFStruct_AppendStringFV(resp, "feature", ev->f8.str) != 0)
            a2dp_SendError(self, "a2dpGcfCallback(): error when appending feature.");
        break;
    case 53:
        if (GCFStruct_CreateEvnt(s->dest, "BSS_A2DP_DISCONNECTED", &resp) != 0)
            resp = 0;
        else if (GCFStruct_AppendIntFV(resp, "handle", s->id) != 0)
            a2dp_SendError(self, "a2dpGcfCallback(): error when appending handle.");
        break;
    case 54:
        CDispatcher_SendInfo2Router(self->owner, ev->f8.str);
        break;
    default:
        a2dp_SendError(self, "a2dpGcfCallback(): Unknown event received");
        break;
    }
    switch (ev->type) {
    case 4:
        if (ev->status == 0) {
            if (ev->f20.h != 0) {
                if (ev->f20.h == 1)
                    StarRec_PAL_strcat(cp, "DTCP");
                else if (ev->f20.h == 2)
                    StarRec_PAL_strcat(cp, "SCMS");
                if (ev->h32 != 0) {
                    if (ev->h32 == 1) {
                        StarRec_PAL_strcat(cp, ", ");
                        StarRec_PAL_strcat(cp, "DTCP");
                    } else if (ev->h32 == 2) {
                        StarRec_PAL_strcat(cp, ", ");
                        StarRec_PAL_strcat(cp, "SCMS");
                    }
                }
            }
            feature = ev->f8.str;
            output = a2dp_coding_name(ev->f12.i);
            if (GCFStruct_AppendIntFV(resp, "handle", s->id) != 0)
                a2dp_SendError(self, "a2dpGcfCallback(): error when appending \"handle\".");
            else if (GCFStruct_AppendStringFV(resp, "remoteFeatures", feature) != 0)
                a2dp_SendError(self, "a2dpGcfCallback(): error when appending \"remoteFeatures\".");
            else if (GCFStruct_AppendStringFV(resp, "contentProtection", "") != 0)
                a2dp_SendError(self, "a2dpGcfCallback(): error when appending \"contentProtection\".");
            else if (GCFStruct_AppendIdentFV(resp, "output", output) != 0)
                a2dp_SendError(self, "a2dpGcfCallback(): error when appending \"output\".");
        } else {
            if (GCFStruct_AppendIntFV(resp, "handle", 0) != 0)
                a2dp_SendError(self, "a2dpGcfCallback(): error when appending \"handle\".");
            else if (GCFStruct_AppendStringFV(resp, "remoteFeatures", "") != 0)
                a2dp_SendError(self, "a2dpGcfCallback(): error when appending \"remoteFeatures\".");
            else if (GCFStruct_AppendStringFV(resp, "contentProtection", "") != 0)
                a2dp_SendError(self, "a2dpGcfCallback(): error when appending \"contentProtection\".");
            else if (GCFStruct_AppendIdentFV(resp, "output", "UNKNOWN") != 0)
                a2dp_SendError(self, "a2dpGcfCallback(): GCFStruct_AppendStringFV() failed.");
        }
        break;
    case 7:
        if (ev->status == 0) {
            switch (*ev->f8.pb) {
            case 0:
                output = a2dp_coding_name(ev->f20.i);
                feature = ev->f16.str;
                if (GCFStruct_AppendIntFV(resp, "handle", s->id) != 0)
                    a2dp_SendError(self, "a2dpGcfCallback(): error when appending \"handle\".");
                else if (GCFStruct_AppendIntFV(resp, "type", *ev->f12.pb) != 0)
                    a2dp_SendError(self, "a2dpGcfCallback(): error when appending \"type\".");
                else if (GCFStruct_AppendStringFV(resp, "feature", feature) != 0)
                    a2dp_SendError(self, "a2dpGcfCallback(): error when appending \"feature\".");
                else if (GCFStruct_AppendIdentFV(resp, "output", output) != 0)
                    a2dp_SendError(self, "a2dpGcfCallback(): error when appending \"output\".");
                break;
            case 1:
                output = a2dp_coding_name(ev->f20.i);
                feature = ev->f16.str;
                if (GCFStruct_AppendIntFV(resp, "handle", s->id) != 0)
                    a2dp_SendError(self, "a2dpGcfCallback(): error when appending \"handle\".");
                else if (GCFStruct_AppendIntFV(resp, "type", *ev->f12.pb) != 0)
                    a2dp_SendError(self, "a2dpGcfCallback(): error when appending \"type\".");
                else if (GCFStruct_AppendStringFV(resp, "feature", feature) != 0)
                    a2dp_SendError(self, "a2dpGcfCallback(): error when appending \"feature\".");
                else if (GCFStruct_AppendIdentFV(resp, "output", output) != 0)
                    a2dp_SendError(self, "a2dpGcfCallback(): error when appending \"output\".");
                break;
            }
        } else {
            if (GCFStruct_AppendIntFV(resp, "handle", 0) != 0)
                a2dp_SendError(self, "a2dpGcfCallback(): error when appending handle.");
            else if (GCFStruct_AppendIntFV(resp, "type", -1) != 0)
                a2dp_SendError(self, "a2dpGcfCallback(): error when appending \"type\".");
            else if (GCFStruct_AppendStringFV(resp, "feature", "") != 0)
                a2dp_SendError(self, "a2dpGcfCallback(): error when appending \"feature\".");
            else if (GCFStruct_AppendIdentFV(resp, "output", "UNKNOWN") != 0)
                a2dp_SendError(self, "a2dpGcfCallback(): error when appending \"output\".");
        }
        break;
    case 16:
        if (ev->status == 0) {
            features = ev->f12.str;
            if (ev->f16.h != 0) {
                if (ev->f16.h == 1)
                    StarRec_PAL_strcat(cp, "DTCP");
                else if (ev->f16.h == 2)
                    StarRec_PAL_strcat(cp, "SCMS");
                if (ev->h28 != 0) {
                    if (ev->h28 == 1) {
                        StarRec_PAL_strcat(cp, ", ");
                        StarRec_PAL_strcat(cp, "DTCP");
                    } else if (ev->h28 == 2) {
                        StarRec_PAL_strcat(cp, ", ");
                        StarRec_PAL_strcat(cp, "SCMS");
                    }
                }
            }
            if (GCFStruct_AppendIntFV(resp, "type", *ev->f8.pb) != 0)
                a2dp_SendError(self, "a2dpGcfCallback(): error when appending type.");
            else if (GCFStruct_AppendStringFV(resp, "features", features) != 0)
                a2dp_SendError(self, "a2dpGcfCallback(): error when appending features.");
            else if (GCFStruct_AppendStringFV(resp, "contentProtection", "") != 0)
                a2dp_SendError(self, "a2dpGcfCallback(): error when appending contentProtection.");
        } else {
            if (GCFStruct_AppendIntFV(resp, "type", -1) != 0)
                a2dp_SendError(self, "a2dpGcfCallback(): error when appending type.");
            else if (GCFStruct_AppendStringFV(resp, "features", "") != 0)
                a2dp_SendError(self, "a2dpGcfCallback(): error when appending features.");
            else if (GCFStruct_AppendStringFV(resp, "contentProtection", "") != 0)
                a2dp_SendError(self, "a2dpGcfCallback(): error when appending contentProtection.");
        }
        break;
    }
    switch (ev->type) {
    case 4:
        if (ev->status != 0 && s->io != 0) {
            _io_close(s->io);
            s->io = 0;
            s->active = 0;
        }
        break;
    case 7:
        if (ev->status != 0 && s->io != 0) {
            _io_close(s->io);
            s->io = 0;
            s->active = 0;
        }
        break;
    case 15:
        if (ev->status == 0 && s->io != 0) {
            _io_close(s->io);
            s->io = 0;
            s->active = 0;
        }
        break;
    case 8:
    case 53:
        if (s->io != 0) {
            _io_close(s->io);
            s->io = 0;
            s->active = 0;
        }
        break;
    }
    if (resp != 0)
        CDispatcher_SendGCFStruct2Router(self->owner, resp);
    if (feature != 0)
        internStarRec_PAL_free(feature);
    if (features != 0)
        internStarRec_PAL_free(features);
}
