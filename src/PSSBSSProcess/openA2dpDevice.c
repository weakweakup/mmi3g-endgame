/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */

struct a2dp_stream {
    void **owner;
    int pad;
    int active;
    void *io;
    char *dest;
    void *pending;
};

struct a2dp {
    void *owner;
    int pad[2];
    int stream_count;
    int pad1[3];
    struct a2dp_stream *streams;
};

struct a2dp_req {
    int pad[3];
    char **addr;
};

struct a2dp_io_config {
    void (*callback)(void *event);
    int source;
    struct a2dp_stream *stream;
};

int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("CDispatcher_SendInfo2Router");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("StarRec_PAL_strlen");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("internStarRec_PAL_calloc");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("StarRec_PAL_strncpy");
void internStarRec_PAL_free(void *p) __asm__("internStarRec_PAL_free");
void a2dp_SendError(struct a2dp *self, const char *msg) __asm__("FUN_081ca8ec");
void *_io_open(const char *path, struct a2dp_io_config *config) __asm__("FUN_081d8018");
void a2dp_ioCallback(void *event) __asm__("FUN_081ccab0");
void a2dp_dbg_conn(const char *tag, int a, int b, int c);

struct a2dp_stream *openA2dpDevice(struct a2dp *self, struct a2dp_req *req, int source) __asm__("FUN_081cad14");

struct a2dp_stream *openA2dpDevice(struct a2dp *self, struct a2dp_req *req, int source)
{
    int i;
    struct a2dp_stream *s = 0;
    char *addr;
    unsigned int len;
    struct a2dp_io_config config;

    for (i = 0; i < self->stream_count && self->streams[i].active == 1; i++)
        ;
    a2dp_dbg_conn("a2dpopen", i, i >= self->stream_count, self->stream_count);
    if (i >= self->stream_count) {
        CDispatcher_SendInfo2Router(self->owner, "WARNING openA2dpDevice() no free instance available.");
        goto out;
    }
    s = &self->streams[i];
    addr = *req->addr;
    len = StarRec_PAL_strlen(addr);
    s->dest = internStarRec_PAL_calloc(len + 1, 1);
    if (s->dest == 0) {
        a2dp_SendError(self, "openA2dpDevice(): StarRec_PAL_calloc(GCFString) failed.");
        s = 0;
    } else {
        StarRec_PAL_strncpy(s->dest, addr, len);
        config.callback = a2dp_ioCallback;
        config.stream = s;
        config.source = source;
        s->io = _io_open("/dev/bt/a2dpdev/", &config);
        if (s->io == 0) {
            a2dp_SendError(self, "openA2dpDevice(): _io_open() failed.");
            internStarRec_PAL_free(s->dest);
            s->dest = 0;
            s = 0;
        } else
            s->active = 1;
    }
out:
    return s;
}
