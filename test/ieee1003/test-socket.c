/*
 * Copyright (C) 2002, Stefan Sinnige.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
 */

#include <netinet/in.h>
#include <sys/socket.h>

extern int printf(const char*, ...);

int
test_socket()
{
    int sd;
    struct sockaddr_in sa_in;
    ssize_t nread;
    char buf[1];
    socklen_t sl;
    int errors = 0;

    printf("[test-socket]\n");
    if ((sd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        printf("socket not functioning properly\n");
        return 1;
    }
    sa_in.sin_family      = AF_INET;
    sa_in.sin_port        = htons(7);
    sa_in.sin_addr.s_addr = htonl(0xC0A80001); /* 192.168.0.1 */
    if ((connect(sd, (const struct sockaddr*) &sa_in, sizeof(sa_in))) == -1) {
        printf("connect not functioning properly\n");
        return 1;
    }
    if ((nread = recv(sd, (void*) buf, sizeof(buf), 0)) == -1) {
        printf("recv not functioning properly\n");
        ++errors;
    }
    if (send(sd, (void*) buf, nread, 0) == -1) {
        printf("send not functioning properly\n");
        ++errors;
    }
    if (shutdown(sd, SHUT_RDWR) == -1) {
        printf("shutdown not functioning properly\n");
        ++errors;
    }
    if (close(sd) == -1) {
        printf("close not functioning properly\n");
        ++errors;
    }
    return errors;
}

