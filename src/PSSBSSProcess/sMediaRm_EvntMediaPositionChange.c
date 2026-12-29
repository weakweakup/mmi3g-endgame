/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaRm {
    void *owner;
    char pad4[0x22c - 4];
    void *dev;
    char pad230[0x264 - 0x230];
    int position;
};

#include "mediarm_ext.h"

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("CDispatcher_SendError2Router");
int GCFStruct_GetInteger(void *req, const char *key, int **value) __asm__("GCFStruct_GetInteger");
int MediaRm_ResMgr_StatusChange(struct MediaRm *m, int status) __asm__("FUN_081ffd38");

int sMediaRm_EvntMediaPositionChange(void *p, void *ev) __asm__("FUN_08200538");

int sMediaRm_EvntMediaPositionChange(void *p, void *ev)
{
    struct MediaRm *m = p;
    int ret = 0;
    int *pos = 0;

    if (m == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner,
            "sMediaRm_EvntMediaPositionChange(), invalid parameter \"pEvntGCFStruct\".");
    } else if (GCFStruct_GetInteger(ev, "position", &pos) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, "sMediaRm_EvntMediaPositionChange(), GCFStruct_GetIdentifier() failed for parameter position.");
    } else {
        m->position = *pos;
        if (m->dev != 0 && MediaRm_Ext(m->dev) != 0)
            MediaRm_Ext(m->dev)->reports++;
    }
    if (MediaRm_ResMgr_StatusChange(m, 32) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner,
            "sMediaRm_EvntMediaPositionChange(), MediaRm_ResMgr_StatusChange failed.");
    }
    return ret;
}
