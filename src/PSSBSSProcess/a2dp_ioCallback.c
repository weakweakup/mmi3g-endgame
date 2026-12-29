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

extern const char str_result[] __asm__("s_0837d17c");
extern const char str_reason[] __asm__("s_0837d328");
extern const char str_handle[] __asm__("s_0837d5f0");
extern const char str_remoteFeatures[] __asm__("s_0837d630");
extern const char str_contentProtection[] __asm__("s_0837d678");
extern const char str_output[] __asm__("s_0837d68c");
extern const char str_UNKNOWN[] __asm__("s_0837d694");
extern const char str_feature[] __asm__("s_0837d7bc");
extern const char str_type[] __asm__("s_0837e0f0");
extern const char str_features[] __asm__("s_0837e13c");
extern const char str_comma[] __asm__("d_0837ee36+2");
extern const char str_empty[] __asm__("d_0837f02b+1");
extern const char str_SCMS[] __asm__("s_0837ee0c");
extern const char str_DTCP[] __asm__("s_0837ee14");
extern const char BSS_A2DP_OK[] __asm__("s_0837e408");
extern const char BSS_A2DP_ERROR[] __asm__("s_0837d3e4");
extern const char BSS_A2DP_REASON_DEFAULT[] __asm__("s_0837d184");
extern const char BSS_A2DP_REOPEN_REQUEST[] __asm__("s_0837eab8");
extern const char BSS_A2DP_START_REQUEST[] __asm__("s_0837eb00");
extern const char BSS_A2DP_IDLED[] __asm__("s_0837eb18");
extern const char BSS_A2DP_SUSPENDED[] __asm__("s_0837eb28");
extern const char BSS_A2DP_RECONFIGURE_REQUEST[] __asm__("s_0837eb3c");
extern const char BSS_A2DP_DISCONNECTED[] __asm__("s_0837eb90");
extern const char msg_result[] __asm__("s_0837e414");
extern const char msg_reason[] __asm__("s_0837ea88");
extern const char msg_type[] __asm__("s_0837ead0");
extern const char msg_feature[] __asm__("s_0837eb5c");
extern const char msg_handle[] __asm__("s_0837eba8");
extern const char msg_unknown[] __asm__("s_0837ebd8");
extern const char msg_qRemoteFeatures[] __asm__("s_0837ec08");
extern const char msg_qContentProtection[] __asm__("s_0837ec44");
extern const char msg_appendString[] __asm__("s_0837ec84");
extern const char msg_qHandle[] __asm__("s_0837ecbc");
extern const char msg_qType[] __asm__("s_0837ecf0");
extern const char msg_qFeature[] __asm__("s_0837ed20");
extern const char msg_qOutput[] __asm__("s_0837ed54");
extern const char msg_features[] __asm__("s_0837ed88");
extern const char msg_contentProtection[] __asm__("s_0837edbc");
extern const char reason_e708[] __asm__("s_0837e4d4");
extern const char reason_e6e8[] __asm__("s_0837e4b4");
extern const char reason_e728[] __asm__("s_0837e4f4");
extern const char reason_e74c[] __asm__("s_0837e518");
extern const char reason_e6bc[] __asm__("s_0837e488");
extern const char reason_e78c[] __asm__("s_0837e558");
extern const char reason_e7b0[] __asm__("s_0837e57c");
extern const char reason_e764[] __asm__("s_0837e530");
extern const char reason_e7d8[] __asm__("s_0837e5a4");
extern const char reason_e7fc[] __asm__("s_0837e5c8");
extern const char reason_e698[] __asm__("s_0837e464");
extern const char reason_e86c[] __asm__("s_0837e638");
extern const char reason_da58[] __asm__("s_0837d824");
extern const char reason_e84c[] __asm__("s_0837e618");
extern const char reason_e88c[] __asm__("s_0837e658");
extern const char reason_e8b0[] __asm__("s_0837e67c");
extern const char reason_e820[] __asm__("s_0837e5ec");
extern const char reason_e8fc[] __asm__("s_0837e6c8");
extern const char reason_e928[] __asm__("s_0837e6f4");
extern const char reason_e8dc[] __asm__("s_0837e6a8");
extern const char reason_e94c[] __asm__("s_0837e718");
extern const char reason_d7d8[] __asm__("s_0837d5a4");
extern const char reason_e678[] __asm__("s_0837e444");
extern const char reason_e9f0[] __asm__("s_0837e7bc");
extern const char reason_ea20[] __asm__("s_0837e7ec");
extern const char reason_e9c4[] __asm__("s_0837e790");
extern const char reason_ea48[] __asm__("s_0837e814");
extern const char reason_d768[] __asm__("s_0837d534");
extern const char reason_e998[] __asm__("s_0837e764");
extern const char reason_eaa0[] __asm__("s_0837e86c");
extern const char reason_eac4[] __asm__("s_0837e890");
extern const char reason_ea70[] __asm__("s_0837e83c");
extern const char reason_eae8[] __asm__("s_0837e8b4");
extern const char reason_eb14[] __asm__("s_0837e8e0");
extern const char reason_e974[] __asm__("s_0837e740");
extern const char reason_eb98[] __asm__("s_0837e964");
extern const char reason_ebc4[] __asm__("s_0837e990");
extern const char reason_eb70[] __asm__("s_0837e93c");
extern const char reason_ebf8[] __asm__("s_0837e9c4");
extern const char reason_ec1c[] __asm__("s_0837e9e8");
extern const char reason_eb44[] __asm__("s_0837e910");
extern const char reason_ec60[] __asm__("s_0837ea2c");
extern const char reason_ec7c[] __asm__("s_0837ea48");
extern const char reason_ec44[] __asm__("s_0837ea10");
extern const char reason_eca4[] __asm__("s_0837ea70");

int StarRec_LL_search(void *list, void *item, int key, int (*cmp)(int, int)) __asm__("FUN_08047fe4");
int StarRec_LL_remove(void *list, int key) __asm__("FUN_08046710");
int avrcp_differ(int a, int b) __asm__("FUN_081cd130");
const char *a2dp_coding_name(int decoded) __asm__("FUN_081cc8d8");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
int GCFStruct_CreateEvnt(const char *dest, const char *name, void **evt) __asm__("FUN_08048ab8");

void a2dp_dbg_conn(const char *tag, int a, int b, int c);
void a2dp_ioCallback(struct a2dp_ioev *ev, struct a2dp_iostream *s) __asm__("FUN_081cc8f8");

static __inline__ const char *a2dp_resultStr(unsigned char r)
{
    const char *s;

    switch (r) {
    case 0:
        s = BSS_A2DP_OK;
        break;
    case 1:
        s = BSS_A2DP_ERROR;
        break;
    default:
        s = BSS_A2DP_ERROR;
        break;
    }
    return s;
}

static __inline__ const char *a2dp_reasonStr(unsigned char r)
{
    const char *s;

    switch (r) {
    case 0:
        s = reason_e708;
        break;
    case 1:
        s = reason_e6e8;
        break;
    case 2:
        s = reason_e728;
        break;
    case 3:
        s = reason_e74c;
        break;
    case 4:
        s = reason_e6bc;
        break;
    case 5:
        s = reason_e78c;
        break;
    case 6:
        s = reason_e7b0;
        break;
    case 7:
        s = reason_e764;
        break;
    case 8:
        s = reason_e7d8;
        break;
    case 9:
        s = reason_e7fc;
        break;
    case 10:
        s = reason_e698;
        break;
    case 11:
        s = reason_e86c;
        break;
    case 12:
        s = reason_da58;
        break;
    case 13:
        s = reason_e84c;
        break;
    case 14:
        s = reason_e88c;
        break;
    case 15:
        s = reason_e8b0;
        break;
    case 16:
        s = reason_e820;
        break;
    case 17:
        s = reason_e8fc;
        break;
    case 18:
        s = reason_e928;
        break;
    case 19:
        s = reason_e8dc;
        break;
    case 20:
        s = reason_e94c;
        break;
    case 21:
        s = reason_d7d8;
        break;
    case 22:
        s = reason_e678;
        break;
    case 23:
        s = reason_e9f0;
        break;
    case 24:
        s = reason_ea20;
        break;
    case 25:
        s = reason_e9c4;
        break;
    case 26:
        s = reason_ea48;
        break;
    case 27:
        s = reason_d768;
        break;
    case 28:
        s = reason_e998;
        break;
    case 29:
        s = reason_eaa0;
        break;
    case 30:
        s = reason_eac4;
        break;
    case 31:
        s = reason_ea70;
        break;
    case 32:
        s = reason_eae8;
        break;
    case 33:
        s = reason_eb14;
        break;
    case 34:
        s = reason_e974;
        break;
    case 35:
        s = reason_eb98;
        break;
    case 36:
        s = reason_ebc4;
        break;
    case 37:
        s = reason_eb70;
        break;
    case 38:
        s = reason_ebf8;
        break;
    case 39:
        s = reason_ec1c;
        break;
    case 40:
        s = reason_eb44;
        break;
    case 41:
        s = reason_ec60;
        break;
    case 48:
        s = reason_ec7c;
        break;
    case 49:
        s = reason_ec44;
        break;
    case 254:
        s = reason_eca4;
        break;
    case 255:
        s = str_empty;
        break;
    default:
        s = BSS_A2DP_REASON_DEFAULT;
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
        if (GCFStruct_AppendIdentFV(resp, str_result, a2dp_resultStr(ev->status)) != 0)
            a2dp_SendError(self, msg_result);
        if (GCFStruct_AppendStringFV(resp, str_reason, a2dp_reasonStr(ev->reason)) != 0)
            a2dp_SendError(self, msg_reason);
        break;
    case 48:
        if (ev->status == 0) {
            feature = ev->f8.str;
            if (GCFStruct_CreateEvnt(s->dest, BSS_A2DP_REOPEN_REQUEST, &resp) != 0)
                resp = 0;
            else if (GCFStruct_AppendIntFV(resp, str_handle, s->id) != 0)
                a2dp_SendError(self, msg_handle);
            else if (GCFStruct_AppendIntFV(resp, str_type, *ev->f12.pb) != 0)
                a2dp_SendError(self, msg_type);
            else if (GCFStruct_AppendStringFV(resp, str_feature, feature) != 0)
                a2dp_SendError(self, msg_feature);
        }
        break;
    case 49:
        if (GCFStruct_CreateEvnt(s->dest, BSS_A2DP_START_REQUEST, &resp) != 0)
            resp = 0;
        else if (GCFStruct_AppendIntFV(resp, str_handle, s->id) != 0)
            a2dp_SendError(self, msg_handle);
        break;
    case 50:
        if (GCFStruct_CreateEvnt(s->dest, BSS_A2DP_IDLED, &resp) != 0)
            resp = 0;
        else if (GCFStruct_AppendIntFV(resp, str_handle, s->id) != 0)
            a2dp_SendError(self, msg_handle);
        break;
    case 51:
        if (GCFStruct_CreateEvnt(s->dest, BSS_A2DP_SUSPENDED, &resp) != 0)
            resp = 0;
        else if (GCFStruct_AppendIntFV(resp, str_handle, s->id) != 0)
            a2dp_SendError(self, msg_handle);
        break;
    case 52:
        if (GCFStruct_CreateEvnt(s->dest, BSS_A2DP_RECONFIGURE_REQUEST, &resp) != 0)
            resp = 0;
        else if (GCFStruct_AppendIntFV(resp, str_handle, s->id) != 0)
            a2dp_SendError(self, msg_handle);
        else if (GCFStruct_AppendStringFV(resp, str_feature, ev->f8.str) != 0)
            a2dp_SendError(self, msg_feature);
        break;
    case 53:
        if (GCFStruct_CreateEvnt(s->dest, BSS_A2DP_DISCONNECTED, &resp) != 0)
            resp = 0;
        else if (GCFStruct_AppendIntFV(resp, str_handle, s->id) != 0)
            a2dp_SendError(self, msg_handle);
        break;
    case 54:
        CDispatcher_SendInfo2Router(self->owner, ev->f8.str);
        break;
    default:
        a2dp_SendError(self, msg_unknown);
        break;
    }
    switch (ev->type) {
    case 4:
        if (ev->status == 0) {
            if (ev->f20.h != 0) {
                if (ev->f20.h == 1)
                    StarRec_PAL_strcat(cp, str_DTCP);
                else if (ev->f20.h == 2)
                    StarRec_PAL_strcat(cp, str_SCMS);
                if (ev->h32 != 0) {
                    if (ev->h32 == 1) {
                        StarRec_PAL_strcat(cp, str_comma);
                        StarRec_PAL_strcat(cp, str_DTCP);
                    } else if (ev->h32 == 2) {
                        StarRec_PAL_strcat(cp, str_comma);
                        StarRec_PAL_strcat(cp, str_SCMS);
                    }
                }
            }
            feature = ev->f8.str;
            output = a2dp_coding_name(ev->f12.i);
            if (GCFStruct_AppendIntFV(resp, str_handle, s->id) != 0)
                a2dp_SendError(self, msg_qHandle);
            else if (GCFStruct_AppendStringFV(resp, str_remoteFeatures, feature) != 0)
                a2dp_SendError(self, msg_qRemoteFeatures);
            else if (GCFStruct_AppendStringFV(resp, str_contentProtection, str_empty) != 0)
                a2dp_SendError(self, msg_qContentProtection);
            else if (GCFStruct_AppendIdentFV(resp, str_output, output) != 0)
                a2dp_SendError(self, msg_qOutput);
        } else {
            if (GCFStruct_AppendIntFV(resp, str_handle, 0) != 0)
                a2dp_SendError(self, msg_qHandle);
            else if (GCFStruct_AppendStringFV(resp, str_remoteFeatures, str_empty) != 0)
                a2dp_SendError(self, msg_qRemoteFeatures);
            else if (GCFStruct_AppendStringFV(resp, str_contentProtection, str_empty) != 0)
                a2dp_SendError(self, msg_qContentProtection);
            else if (GCFStruct_AppendIdentFV(resp, str_output, str_UNKNOWN) != 0)
                a2dp_SendError(self, msg_appendString);
        }
        break;
    case 7:
        if (ev->status == 0) {
            switch (*ev->f8.pb) {
            case 0:
                output = a2dp_coding_name(ev->f20.i);
                feature = ev->f16.str;
                if (GCFStruct_AppendIntFV(resp, str_handle, s->id) != 0)
                    a2dp_SendError(self, msg_qHandle);
                else if (GCFStruct_AppendIntFV(resp, str_type, *ev->f12.pb) != 0)
                    a2dp_SendError(self, msg_qType);
                else if (GCFStruct_AppendStringFV(resp, str_feature, feature) != 0)
                    a2dp_SendError(self, msg_qFeature);
                else if (GCFStruct_AppendIdentFV(resp, str_output, output) != 0)
                    a2dp_SendError(self, msg_qOutput);
                break;
            case 1:
                output = a2dp_coding_name(ev->f20.i);
                feature = ev->f16.str;
                if (GCFStruct_AppendIntFV(resp, str_handle, s->id) != 0)
                    a2dp_SendError(self, msg_qHandle);
                else if (GCFStruct_AppendIntFV(resp, str_type, *ev->f12.pb) != 0)
                    a2dp_SendError(self, msg_qType);
                else if (GCFStruct_AppendStringFV(resp, str_feature, feature) != 0)
                    a2dp_SendError(self, msg_qFeature);
                else if (GCFStruct_AppendIdentFV(resp, str_output, output) != 0)
                    a2dp_SendError(self, msg_qOutput);
                break;
            }
        } else {
            if (GCFStruct_AppendIntFV(resp, str_handle, 0) != 0)
                a2dp_SendError(self, msg_handle);
            else if (GCFStruct_AppendIntFV(resp, str_type, -1) != 0)
                a2dp_SendError(self, msg_qType);
            else if (GCFStruct_AppendStringFV(resp, str_feature, str_empty) != 0)
                a2dp_SendError(self, msg_qFeature);
            else if (GCFStruct_AppendIdentFV(resp, str_output, str_UNKNOWN) != 0)
                a2dp_SendError(self, msg_qOutput);
        }
        break;
    case 16:
        if (ev->status == 0) {
            features = ev->f12.str;
            if (ev->f16.h != 0) {
                if (ev->f16.h == 1)
                    StarRec_PAL_strcat(cp, str_DTCP);
                else if (ev->f16.h == 2)
                    StarRec_PAL_strcat(cp, str_SCMS);
                if (ev->h28 != 0) {
                    if (ev->h28 == 1) {
                        StarRec_PAL_strcat(cp, str_comma);
                        StarRec_PAL_strcat(cp, str_DTCP);
                    } else if (ev->h28 == 2) {
                        StarRec_PAL_strcat(cp, str_comma);
                        StarRec_PAL_strcat(cp, str_SCMS);
                    }
                }
            }
            if (GCFStruct_AppendIntFV(resp, str_type, *ev->f8.pb) != 0)
                a2dp_SendError(self, msg_type);
            else if (GCFStruct_AppendStringFV(resp, str_features, features) != 0)
                a2dp_SendError(self, msg_features);
            else if (GCFStruct_AppendStringFV(resp, str_contentProtection, str_empty) != 0)
                a2dp_SendError(self, msg_contentProtection);
        } else {
            if (GCFStruct_AppendIntFV(resp, str_type, -1) != 0)
                a2dp_SendError(self, msg_type);
            else if (GCFStruct_AppendStringFV(resp, str_features, str_empty) != 0)
                a2dp_SendError(self, msg_features);
            else if (GCFStruct_AppendStringFV(resp, str_contentProtection, str_empty) != 0)
                a2dp_SendError(self, msg_contentProtection);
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
