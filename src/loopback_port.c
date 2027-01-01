// Reserve a local port before connecting to localhost over TCP.
// macOS 27.3 with a network filter active can report port 0 right after a non-blocking connect();
// Wine caches that value and Steam then rejects its own interface's connection (WineHQ bug 60704).
#include <netinet/in.h>
#include <sys/socket.h>

static int connect_with_port(int fd, const struct sockaddr *to, socklen_t len) {
    if (to && to->sa_family == AF_INET && len >= sizeof(struct sockaddr_in) &&
        (ntohl(((const struct sockaddr_in *)to)->sin_addr.s_addr) >> 24) == 127) {
        int type = 0;
        socklen_t tl = sizeof type;
        struct sockaddr_in me = {0};
        socklen_t ml = sizeof me;
        if (!getsockopt(fd, SOL_SOCKET, SO_TYPE, &type, &tl) && type == SOCK_STREAM &&
            !getsockname(fd, (struct sockaddr *)&me, &ml) && me.sin_family == AF_INET && me.sin_port == 0) {
            me.sin_len = sizeof me;
            if (me.sin_addr.s_addr == INADDR_ANY) me.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
            bind(fd, (struct sockaddr *)&me, sizeof me); // if this fails, connect() behaves as before
        }
    }
    return connect(fd, to, len);
}

__attribute__((used, section("__DATA,__interpose")))
static const struct { const void *replacement, *original; } hook = {
    (const void *)connect_with_port, (const void *)connect};
