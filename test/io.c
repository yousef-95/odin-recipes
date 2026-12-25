#include <sys/types.h>
#include <stddef.h>
#include <unistd.h>
#include <errno.h>

/* Write exactly n bytes unless an error occurs */
ssize_t writen(int fd, const void *buf, size_t n)
{
    size_t remaining = n;
    const char *ptr = buf;

    while (remaining > 0) {
        ssize_t written = write(fd, ptr, remaining);

        if (written < 0) {
            if (errno == EINTR)
                continue;
            return -1;
        }

        if (written == 0)
            return -1;

        remaining -= (size_t)written;
        ptr += written;
    }

    return (ssize_t)n;
}

/* Read one line, including '\n', and null-terminate */
ssize_t readline(int fd, char *buf, size_t maxlen)
{
    size_t i = 0;

    if (maxlen == 0)
        return -1;

    while (i < maxlen - 1) {
        char c;
        ssize_t n = read(fd, &c, 1);

        if (n < 0) {
            if (errno == EINTR)
                continue;
            return -1;
        }

        if (n == 0)
            break;

        buf[i++] = c;

        if (c == '\n')
            break;
    }

    buf[i] = '\0';
    return (ssize_t)i;
}